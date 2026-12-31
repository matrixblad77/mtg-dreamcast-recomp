#pragma once
#include "mtg_trace.h"
#include <condition_variable>
#include <deque>
#include <fstream>
#include <thread>
#include <utility>

namespace dream::render {
// Optional, private, pack-local read-ahead. Only the render thread reads the
// pack index and LRU. The worker owns path copies and never calls Vulkan.
class PackAhead {
    using Key = std::uint64_t;
    struct Job {
        Key key;
        std::filesystem::path path;
        unsigned w,h;
        size_t bytes() const { return size_t(w)*h*4; }
    };
    std::unordered_map<Key,std::vector<Job>> groups;
    std::deque<Job> jobs;
    std::unordered_map<Key,png::Image> ready;
    std::mutex mutex;
    std::condition_variable cv;
    bool stopping=false;
    Key running=0;
    bool discard=false;
    size_t reserved=0;
    std::thread worker;

    void run() {
        for (;;) {
            std::unique_lock lock(mutex);
            cv.wait(lock,[&]{return stopping || !jobs.empty();});
            if(stopping) return;
            auto j=std::move(jobs.front());
            jobs.pop_front();
            running=j.key;
            discard=false;
            lock.unlock();
            png::Image image;
            auto t=trace_mtg::us();
            bool ok=false;
            try {
                // Reject unexpected dimensions before allocating speculative memory.
                unsigned char header[24];
                std::ifstream input(j.path,std::ios::binary);
                auto be=[](const unsigned char* p) {
                    return (unsigned(p[0])<<24)|(unsigned(p[1])<<16)|(unsigned(p[2])<<8)|unsigned(p[3]);
                };
                if(input.read(reinterpret_cast<char*>(header),24) &&
                   be(header+16)==j.w && be(header+20)==j.h)
                    ok=png::read_file(j.path,image,nullptr) && image.width==j.w && image.height==j.h;
            } catch (...) { ok=false; }
            auto elapsed=trace_mtg::us()-t;
            lock.lock();
            bool kept=false;
            if(ok && !discard && !stopping) {
                try { kept=ready.emplace(j.key,std::move(image)).second; }
                catch(...) {} // Optional. A miss uses the synchronous reader.
            }
            if(!kept)reserved-=j.bytes();
            running=0;
            lock.unlock();
            trace_mtg::log("worker",j.key,elapsed,j.bytes(),kept);
        }
    }
public:
    ~PackAhead(){
        {std::lock_guard lock(mutex);stopping=true;}
        cv.notify_one();
        if(worker.joinable())worker.join();
    }
    template<typename Index>
    void load(const std::filesystem::path& dir,const Index& index) {
        std::ifstream file(dir.parent_path()/"read-ahead.txt");
        Key trigger,key;
        unsigned w,h;
        for(int i=0;i<256 && (file>>std::hex>>trigger>>key>>std::dec>>w>>h);++i){
            auto it=index.find(key);
            if(it!=index.end() && key && w && h && w<=4096 && h<=4096)
                groups[trigger].push_back({key,it->second,w,h});
        }
        if(!groups.empty())worker=std::thread([this]{run();});
    }
    template<typename Cache>
    void request(Key trigger,const Cache& cached,size_t available) {
        auto group=groups.find(trigger);
        if(group==groups.end())return;
        std::lock_guard lock(mutex);
        auto cap=std::min<size_t>(available,384u<<20);
        for(auto& j:group->second){
            if(cached.count(j.key) || ready.count(j.key) || j.key==running ||
               reserved+j.bytes()>cap)continue;
            if(std::any_of(jobs.begin(),jobs.end(),[&](const Job& x){return x.key==j.key;}))continue;
            jobs.push_back(std::move(j));
            reserved+=jobs.back().bytes();
        }
        groups.erase(group);
        cv.notify_one();
    }
    bool take(Key key,png::Image& out,size_t& allowance) {
        std::lock_guard lock(mutex);
        auto it=ready.find(key);
        if(it!=ready.end()){
            out=std::move(it->second);
            reserved-=out.pixels.size()*4;
            ready.erase(it);
        }else{
            if(running==key)discard=true;
            for(auto q=jobs.begin();q!=jobs.end();++q)
                if(q->key==key){reserved-=q->bytes();jobs.erase(q);break;}
        }
        allowance-=std::min(allowance,reserved);
        return !out.pixels.empty();
    }
};
} // namespace dream::render
