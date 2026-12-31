#pragma once
#include <filesystem>
#include <fstream>
#include <string>
#include <set>
#include <string_view>
#include <cstdio>
#include <cstdlib>
#include "dreamcomp/settings.h"
#ifndef MTG_TEXTURE_DEFAULT
#define MTG_TEXTURE_DEFAULT "HD_1080P_4X"
#endif
namespace mtg_profiles {
namespace fs = std::filesystem;
inline constexpr const char* original = "ORIGINAL";
inline constexpr const char* sharp = "HD_1080P_4X";
inline constexpr const char* ultra = "HD_4K_8X";
constexpr bool valid(std::string_view s) { return s == original || s == sharp || s == ultra; }
static_assert(valid(MTG_TEXTURE_DEFAULT), "Invalid MTG_TEXTURE_DEFAULT");
inline std::string active, warning;
inline std::string label(const std::string& s) {
    if (s == sharp) return "HD — 1080p (4× Sharp)";
    if (s == ultra) return "HD — 4K (8× Sharp)";
    return "Original — Dreamcast";
}
inline void migrate(dreamcomp::Settings& settings) {
    if (settings.get("texture_profile", "<missing>") != "<missing>") return;
    const auto legacy = settings.get("texture_pack");
    std::string mode = MTG_TEXTURE_DEFAULT;
    if (!legacy.empty()) {
        const auto name = fs::path(legacy).parent_path().filename().string();
        mode = name == "1080p-4x-Sharp" ? sharp : name == "4K-8x-Sharp" ? ultra : original;
    }
    settings.set("texture_profile", mode);
    if (!settings.save()) std::fprintf(stderr, "Could not persist initial texture preference\n");
}
inline bool complete(const fs::path& dir, const std::string& mode) {
    std::ifstream index(dir / "pack.index");
    std::string tag, file;
    if (!std::getline(index,tag)) return false;
    const bool expanded = tag == mode + "/card-info-v1";
    if (!expanded && tag != mode) return false;
    const size_t expected = (mode == sharp ? 1050u : 981u) + (expanded ? 335u : 0u);
    std::set<std::string> keys;
    std::error_code ec;
    std::uintmax_t size;
    while (index >> size >> file) {
        if (!size || file.size()<21 || file.substr(file.size()-4)!=".png" ||
            file.find_first_of("/\\:")!=std::string::npos ||
            file[file.size()-21] != '_' || file.substr(file.size()-20,16).find_first_not_of("0123456789abcdef") != std::string::npos || !keys.insert(file.substr(file.size()-20,16)).second ||
            fs::file_size(dir/"Textures"/file,ec)!=size || ec) return false;
    }
    if (!index.eof() || keys.size()!=expected) return false;
    size_t count=0;
    for (fs::directory_iterator it(dir/"Textures",ec),end; !ec && it!=end; it.increment(ec)) {
        if (!it->is_regular_file(ec) || ec) return false;
        ++count;
    }
    return !ec && count==keys.size();
}
inline fs::path select(const fs::path& root, const std::string& mode) {
    active=original;
    warning.clear();
    if (mode == original) return {};
    if (!valid(mode)) warning="Invalid texture selection. Using Original.";
    else {
        // RecompLauncher can keep player settings outside the installed application.
        auto resources = root;
#ifdef _WIN32
        if (const auto* bundle = _wgetenv(L"MTG_PORTABLE_RESOURCES"); bundle && *bundle)
            resources = fs::path(bundle);
#endif
        const auto dir=resources/"texture-packs"/(mode==sharp?"1080p-4x-sharp":"4k-8x-sharp");
        if (complete(dir,mode)) { active=mode; return dir/"Textures"; }
        warning=label(mode)+" is missing or incomplete. Using Original. Restore the pack and restart.";
    }
    std::fprintf(stderr,"%s\n",warning.c_str());
    return {};
}
}

