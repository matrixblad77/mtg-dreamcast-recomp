#pragma once
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <mutex>
namespace trace_mtg {
inline long long us(){return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();}
inline thread_local int moves=0, clicks=0;
inline thread_local long long wait=0,submit=0,present=0,poll=0,render=0;
inline void log(const char* what,long long a=0,long long b=0,long long c=0,long long d=0,bool flush=false){
 static const bool enabled=[](){
  const char* value=std::getenv("MTG_DEVELOPER_TRACE");
  return value && value[0]=='1' && !value[1];
 }();
 if(!enabled)return;
 static std::mutex guard;
 std::lock_guard lock(guard);
 static FILE* f=[](){
  const char* env=std::getenv("DREAMCOMP_SETTINGS");
  auto path=env?std::filesystem::path(env).parent_path():std::filesystem::current_path();
  return _wfopen((path/("mtg-trace-"+std::to_string(us())+".csv")).c_str(),L"wb");
 }();
 if(!f)return;
 std::fprintf(f,"%lld,%s,%lld,%lld,%lld,%lld,%lld,%lld,%lld,%lld,%lld,%d,%d\n",us(),what,a,b,c,d,poll,render,wait,submit,present,moves,clicks);
 if(flush)std::fflush(f);
}
template<class F> auto time(long long& field,F fn){auto t=us();auto r=fn();field+=us()-t;return r;}
inline void frame(unsigned n){
 log("frame",n,0,0,0,n%60==0);
 poll=render=wait=submit=present=moves=clicks=0;
}
}
