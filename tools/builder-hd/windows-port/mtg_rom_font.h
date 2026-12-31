#pragma once

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <algorithm>
#include <cstdint>

namespace mtg_rom_font {

// Dreamcast ROMFONT bitmap layout. See KallistiOS's dc/biosfont.h.
constexpr unsigned height = 24;
constexpr unsigned wide = 24;
constexpr unsigned narrow = 12;
constexpr unsigned wide_start = 288 * narrow * height / 8;
constexpr unsigned wide_slots = 7056;
constexpr unsigned font_bytes = wide_start + wide_slots * wide * height / 8;
constexpr unsigned bios_offset = 0x100020;

class GlyphSurface {
public:
    GlyphSurface() {
        if (!dc_) return;
        BITMAPINFO info{};
        info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth = wide;
        info.bmiHeader.biHeight = -static_cast<LONG>(height);
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        void* pixels = nullptr;
        bitmap_ = CreateDIBSection(dc_, &info, DIB_RGB_COLORS, &pixels, nullptr, 0);
        if (!bitmap_) return;
        pixels_ = static_cast<std::uint32_t*>(pixels);
        old_bitmap_ = SelectObject(dc_, bitmap_);
        SetTextColor(dc_, RGB(255, 255, 255));
        SetBkMode(dc_, TRANSPARENT);
    }

    ~GlyphSurface() {
        if (old_font_) SelectObject(dc_, old_font_);
        if (font_) DeleteObject(font_);
        if (old_bitmap_) SelectObject(dc_, old_bitmap_);
        if (bitmap_) DeleteObject(bitmap_);
        if (dc_) DeleteDC(dc_);
    }

    bool choose_font(const wchar_t* face, int pixels) {
        if (!pixels_ || !old_bitmap_) return false;
        HFONT next = CreateFontW(-pixels, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, NONANTIALIASED_QUALITY,
            DEFAULT_PITCH, face);
        if (!next) return false;
        const auto previous = SelectObject(dc_, next);
        if (!previous || previous == HGDI_ERROR) {
            DeleteObject(next);
            return false;
        }
        if (font_) DeleteObject(font_);
        else old_font_ = previous;
        font_ = next;
        return true;
    }

    void rasterize(wchar_t character, unsigned width, std::uint8_t* dest) const {
        WORD glyph{};
        if (GetGlyphIndicesW(dc_, &character, 1, &glyph, GGI_MARK_NONEXISTING_GLYPHS) == GDI_ERROR ||
            glyph == 0xffff) return;
        GdiFlush();
        std::fill_n(pixels_, wide * height, 0u);
        RECT rect{0, 0, static_cast<LONG>(width), static_cast<LONG>(height)};
        DrawTextW(dc_, &character, 1, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        GdiFlush();
        for (unsigned y = 0; y < height; ++y) {
            for (unsigned x = 0; x < width; ++x) {
                if (!(pixels_[y * wide + x] & 0xffffffu)) continue;
                const unsigned bit = y * width + x;
                dest[bit / 8] |= static_cast<std::uint8_t>(0x80u >> (bit % 8));
            }
        }
    }

private:
    HDC dc_ = CreateCompatibleDC(nullptr);
    HBITMAP bitmap_ = nullptr;
    HFONT font_ = nullptr;
    HGDIOBJ old_bitmap_ = nullptr;
    HGDIOBJ old_font_ = nullptr;
    std::uint32_t* pixels_ = nullptr;
};

inline void install(std::uint8_t* bios) {
    auto* table = bios + bios_offset;
    if (std::any_of(table, table + font_bytes, [](std::uint8_t byte) { return byte != 0; }))
        return;

    GlyphSurface surface;
    constexpr unsigned narrow_bytes = narrow * height / 8;
    constexpr unsigned wide_bytes = wide * height / 8;
    if (surface.choose_font(L"Consolas", 17)) {
        for (unsigned c = 33; c <= 126; ++c)
            surface.rasterize(static_cast<wchar_t>(c), narrow, table + (c - 32) * narrow_bytes);
        surface.rasterize(L'\u00a5', narrow, table + 95 * narrow_bytes);
        for (unsigned c = 160; c <= 255; ++c)
            surface.rasterize(static_cast<wchar_t>(c), narrow, table + (c - 64) * narrow_bytes);
    }

    if (!surface.choose_font(L"MS Gothic", 21)) return;
    for (unsigned row = 1; row <= 84; ++row) {
        if (row > 7 && row < 16) continue;
        const unsigned packed_row = row <= 7 ? row - 1 : row - 9;
        for (unsigned cell = 1; cell <= 94; ++cell) {
            const unsigned slot = packed_row * 94 + cell - 1;
            if (slot >= wide_slots) break;
            unsigned lead = (row - 1) / 2 + 0x81;
            if (lead > 0x9f) lead += 0x40;
            const unsigned trail = row % 2 == 0 ? cell + 0x9e :
                cell + 0x3f + static_cast<unsigned>(cell >= 64);
            const char sjis[] = {static_cast<char>(lead), static_cast<char>(trail)};
            wchar_t character{};
            if (MultiByteToWideChar(932, MB_ERR_INVALID_CHARS, sjis, 2, &character, 1) == 1)
                surface.rasterize(character, wide, table + wide_start + slot * wide_bytes);
        }
    }
}

} // namespace mtg_rom_font
#endif
