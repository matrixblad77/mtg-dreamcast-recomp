#pragma once
#include <filesystem>
#include <fstream>

// ModDisc scans a whole root. Reject extra entries and links so the built-in
// overlay cannot replace anything outside the five approved extents.
inline bool complete_tutorial_set(const std::filesystem::path& root) {
    namespace fs = std::filesystem;
    try {
        if (fs::is_symlink(root) || !fs::is_directory(root) ||
            fs::is_symlink(root / "TUTOR") || !fs::is_directory(root / "TUTOR"))
            return false;
        size_t count = 0;
        for (const auto& entry : fs::recursive_directory_iterator(root)) {
            if (entry.is_symlink() || ++count > 6)
                return false;
        }
        constexpr unsigned sizes[] = {33253376, 24596480, 55912448, 22165504, 69945344};
        for (int i = 0; i < 5; ++i) {
            auto file = root / "TUTOR" / ("A" + std::to_string(i + 1) + ".SFD");
            if (!fs::is_regular_file(file) || fs::file_size(file) != sizes[i] ||
                !std::ifstream(file, std::ios::binary))
                return false;
        }
        return count == 6;
    } catch (const fs::filesystem_error&) {
        return false;
    }
}
