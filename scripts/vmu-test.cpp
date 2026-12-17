// Run only through Test-Vmu.py inside its disposable directory.
#include "dream/runtime/maple/maple.h"
#include <cassert>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace dream::maple;
namespace fs = std::filesystem;
static const char* fault = "";
extern "C" bool vmu_fault(const char* stage) {
    if (!std::strcmp(fault, "crash") && !std::strcmp(stage, "replace")) {
        assert(fs::file_size("test.bin") == 131072);
        assert(std::ifstream("test.bin", std::ios::binary).get() == 0);
        bool staged = false;
        for (const auto& entry : fs::directory_iterator(".")) {
            auto name = entry.path().filename().string();
            if (name.starts_with("test.bin.tmp.") && name != "test.bin.tmp.other") {
                assert(entry.file_size() == 131072);
                assert(std::ifstream(entry.path(), std::ios::binary).get() == 99);
                staged = true;
            }
        }
        assert(staged);
        std::_Exit(73);
    }
    return !std::strcmp(fault, stage);
}

static Reply write_phase(MemoryCard& card, unsigned value) {
    std::uint32_t args[34] = {kStorage, 0, value};
    Payload out;
    return card.handle(kBlockWrite, args, 34, out);
}

int main(int argc, char** argv) {
    assert((argc == 2 || argc == 3) && fs::exists("disposable-test"));
    std::string mode(argv[1]);
    MemoryCard card;
    const char* path = argc == 3 ? argv[2] : "test.bin";
    if (mode == "deny") {
        assert(card.load(path) == CardStatus::Unreadable);
        assert(!card.save_as(path));
        assert(write_phase(card, 99) == kFileError);
        return 0;
    }
    if (mode == "open") {
        assert(card.load(path) == CardStatus::Ok && card.formatted());
        return 0;
    }
    if (mode == "create") {
        assert(card.load(path) == CardStatus::Missing && !fs::exists(path));
        card.format();
        assert(card.save_as(path));
        assert(fs::file_size(path) == 131072);
        return 0;
    }
    if (mode == "busy") {
        assert(card.load(path) == CardStatus::Unreadable && !card.save());
        assert(!card.save_as(path));
        assert(card.save_as("independent.bin"));
        return 0;
    }
    if (mode == "invalid") {
        assert(card.load(path) == CardStatus::WrongSize && !card.save());
        assert(!card.save_as(path));
        return 0;
    }
    if (mode == "denied") {
#ifdef _WIN32
        HANDLE hold = CreateFileW(L"test.bin", GENERIC_READ, 0, nullptr, OPEN_EXISTING, 0, nullptr);
        assert(hold != INVALID_HANDLE_VALUE);
#endif
        assert(card.load(path) == CardStatus::Unreadable && !card.save_as(path));
        return 0;
    }
    assert(card.load(path) == CardStatus::Ok && card.formatted());
    if (mode == "hold" || mode == "replace-hold") {
        if (mode == "replace-hold") assert(card.save());
        std::puts("ready");
        std::fflush(stdout);
        std::getchar();
    } else if (mode == "reload") {
        assert(card.image()[0] == 42);
    } else if (mode == "write") {
        assert(write_phase(card, 42) == kDeviceReply);
        fault = "flush";
        assert(write_phase(card, 42) == kDeviceReply); // unchanged
    } else if (mode == "bench") {
        using clock = std::chrono::steady_clock;
        for (bool safe : {false, true}) {
            auto start = clock::now();
            for (unsigned i = 1; i <= 100; ++i) {
                if (safe) {
                    assert(write_phase(card, i) == kDeviceReply);
                } else {
                    std::ofstream out("legacy.bin", std::ios::binary);
                    out.write(reinterpret_cast<const char*>(card.image().data()), 131072);
                    assert(out);
                }
            }
            std::printf("%s %.3f ms/write\n", safe ? "safe" : "legacy",
                        std::chrono::duration<double, std::milli>(clock::now()-start).count()/100);
        }
    } else {
#ifdef _WIN32
        if (mode == "sharing") {
            HANDLE reader = CreateFileW(L"test.bin", GENERIC_READ, FILE_SHARE_READ, nullptr,
                                        OPEN_EXISTING, 0, nullptr);
            assert(reader != INVALID_HANDLE_VALUE);
        }
#endif
        auto before = card.image();
        fault = mode.c_str();
        assert(write_phase(card, 99) == kFileError);
        assert(card.image() == before);
    }
}
