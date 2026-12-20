#pragma once

#include <array>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>
#include <string_view>
#include <utility>

namespace mtg::starter_labels {

struct Label {
    std::string_view id;
    std::uint8_t glyph;
    std::string_view text;
};

inline constexpr Label defaults[] = {
#define MTG_STARTER_LABEL(id, glyph, text) {#id, glyph, text},
#include "mtg_starter_deck_labels.inc"
#undef MTG_STARTER_LABEL
};
inline constexpr std::size_t count = sizeof(defaults) / sizeof(defaults[0]);
inline constexpr std::string_view header = "mtg-starter-deck-labels\t1";
inline constexpr std::size_t max_label = 5;
inline constexpr std::size_t max_file = 512;
using Labels = std::array<std::string, count>;

inline bool parse(std::string_view file, Labels& labels) {
    if (file.size() > max_file) return false;
    if (file.starts_with("\xef\xbb\xbf")) file.remove_prefix(3);
    const auto next_line = [&file] {
        const auto newline = file.find('\n');
        auto line = file.substr(0, newline);
        file.remove_prefix(newline == file.npos ? file.size() : newline + 1);
        if (line.ends_with('\r')) line.remove_suffix(1);
        return line;
    };
    if (next_line() != header) return false;

    Labels candidate;
    while (!file.empty()) {
        const auto row = next_line();
        const auto tab = row.find('\t');
        if (tab == row.npos) return false;
        const auto id = row.substr(0, tab);
        const auto text = row.substr(tab + 1);
        if (text.empty() || text.size() > max_label || text.front() == ' ' || text.back() == ' ' ||
            text.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz ") != text.npos) {
            return false;
        }
        std::size_t index = 0;
        while (index < count && defaults[index].id != id) ++index;
        if (index == count || !candidate[index].empty()) return false;
        candidate[index] = text;
    }
    for (const auto& label : candidate) {
        if (label.empty()) return false;
    }
    labels = std::move(candidate);
    return true;
}

inline Labels read_profile(const std::filesystem::path& profile) {
    Labels labels;
    const auto path = profile / "starter-deck-labels.tsv";
    std::error_code error;
    if (!std::filesystem::exists(path, error) && !error) return labels;

    // Read one extra byte to detect oversized files without allocating from their size.
    std::array<char, max_file + 1> bytes;
    std::ifstream input(path, std::ios::binary);
    input.read(bytes.data(), bytes.size());
    if (input.eof() && !input.bad() &&
        parse(std::string_view(bytes.data(), static_cast<std::size_t>(input.gcount())), labels)) {
        std::fputs("mtg: loaded starter deck labels from the profile\n", stdout);
    } else {
        std::fputs("mtg: invalid or unreadable starter-deck-labels.tsv; using default labels\n", stderr);
    }
    return labels;
}

}  // namespace mtg::starter_labels
