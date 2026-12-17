#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

#include "dream/render/display_list.h"
#include "dream/render/input.h"
#include "dream/render/overlay.h"
#include "dream/runtime/host_ext.h"
#include "dream/runtime/input_prompt.h"
#include "dream/runtime/maple/maple.h"
#include "dreamcomp/port.h"
#include "dreamcomp/settings.h"

namespace mtg {

class ButtonPrompts final : public dream::host::Extension {
public:
    bool deck_active = false;
    bool duel_active = false;
    const char* name() const override { return "Game button prompts"; }

    void on_frame(dream::render::Frame& frame) override {
        if ((!deck_active && !duel_active) || !dream::prompt::input.bindings)
            return;
        const auto mode = dreamcomp::settings().get("button_prompts", "auto");
        if (mode == "dreamcast")
            return;

        auto device = dream::prompt::input.device;
        if (mode == "xbox")
            device = Device::Xbox;
        else if (mode == "keyboard_mouse" && device != Device::Mouse)
            device = Device::Keyboard;
        if (device == Device::OtherController)
            return;

        auto& list = frame.lists[static_cast<unsigned>(dream::render::ListType::Translucent)];
        const auto matches = [&](const auto& p, std::uint32_t tsp, std::uint32_t tcw) {
            return p.count == 4 && p.pcw == 0x828C000Au && p.isp == 0xC8800000u &&
                   p.tsp == tsp && p.tcw == tcw;
        };
        auto apply = [&](auto predicate, Prompt kind) {
            const auto at = std::find_if(list.begin(), list.end(), predicate);
            if (at != list.end())
                replace_strip(frame, list, at, device, kind);
        };

        if (deck_active) {
            apply([&](const auto& p) {
                if (!matches(p, 0x949004E2u, 0x140B5A00u))
                    return false;
                const auto* v = &frame.vertices[p.first];
                return v[0].x == 506.f && v[0].y == 38.f && v[3].x == 634.f && v[3].y == 70.f;
            }, Prompt::Exit);
        }
        if (!duel_active)
            return;

        // The English DUEL panel has both choices in the same atlas. A modal text
        // page dims these draws, so only show the hints on the actionable selector.
        const auto card_choice = [&](const auto& p, float y) {
            if (!matches(p, 0x949004EDu, 0x100D9100u))
                return false;
            const auto* v = &frame.vertices[p.first];
            return v[0].x == 320.f && v[0].y == y && v[3].x == 576.f &&
                   v[3].y == y + 32.f && v[0].v == 0.375f && v[3].v == 0.5f;
        };
        const auto card = std::find_if(list.begin(), list.end(), [&](const auto& p) {
            return card_choice(p, 188.f);
        });
        if (card != list.end() && std::any_of(list.begin(), list.end(), [&](const auto& p) {
                return card_choice(p, 236.f);
            })) {
            const auto modal = std::any_of(list.begin(), list.end(), [&](const auto& p) {
                if (!matches(p, 0x949004F6u, 0x400DF200u))
                    return false;
                const auto* v = &frame.vertices[p.first];
                return v[0].x == 68.f && v[0].y == 96.f && v[3].x == 572.f && v[3].y == 384.f;
            });
            if (!modal) {
                const auto anchor = *card;
                const float depth = frame.vertices[anchor.first].z;
                append_badge(frame, list, anchor, 320.f, 276.f, depth, device, Prompt::Read);
                append_badge(frame, list, anchor, 448.f, 276.f, depth, device, Prompt::Back);
            }
            return;
        }

        // The Skip popup's B is a separate glyph; the surrounding Hold/Cancel text
        // is already rendered into the popup texture at the same depth.
        const auto popup = std::find_if(list.begin(), list.end(), [&](const auto& p) {
            if (!matches(p, 0x949004F6u, 0x400D8C00u))
                return false;
            const auto* v = &frame.vertices[p.first];
            return v[0].x == 128.f && v[0].y == 192.f && v[3].x == 512.f && v[3].y == 288.f;
        });
        if (popup != list.end()) {
            const auto depth = frame.vertices[popup->first].z;
            apply([&](const auto& p) {
                if (!matches(p, 0x949004DBu, 0x400A5B00u))
                    return false;
                const auto* v = &frame.vertices[p.first];
                return v[0].x == 190.f && v[0].y == 264.f && v[3].x == 214.f && v[3].y == 288.f &&
                       v[0].u == 0.375f && v[0].v == 0.f &&
                       v[3].u == 0.75f && v[3].v == 0.375f && v[0].z == depth;
            }, Prompt::Cancel);
        }

        // The Skip image is its own font-atlas quad. Its x changes with the phase text.
        // Its UV and y distinguish it from other face-button prompts using the same atlas.
        const auto skip = [&](const auto& p) {
            if (!matches(p, 0x949004DBu, 0x400A5B00u))
                return false;
            const auto* v = &frame.vertices[p.first];
            return v[0].x >= 260.f && v[3].x <= 610.f && v[3].x - v[0].x == 24.f &&
                   v[0].y == 412.f && v[3].y == 436.f &&
                   v[0].u == 0.f && v[0].v == 0.375f &&
                   v[3].u == 0.375f && v[3].v == 0.75f;
        };
        if (std::none_of(list.begin(), list.end(), skip))
            return;

        // The command atlas contains the full Pass tile, including its arrow and word.
        // The other command tiles use different UVs and are left alone.
        apply([&](const auto& p) {
            if (!matches(p, 0x949004EDu, 0x400CDC00u))
                return false;
            const auto* v = &frame.vertices[p.first];
            return v[0].x == 38.f && v[0].y == 176.f && v[3].x == 122.f && v[3].y == 208.f &&
                   v[0].u == 0.65625f && v[0].v == 0.875f &&
                   v[3].u == 0.984375f && v[3].v == 1.f;
        }, Prompt::Pass);
        apply(skip, Prompt::Skip);
    }

private:
    using Device = dream::prompt::Device;
    enum class Prompt { Exit, Pass, Skip, Cancel, Read, Back };
    struct Run { int x, y, width, height; std::uint32_t argb; };
    struct Badge {
        Device device = Device::OtherController;
        std::string label;
        std::vector<Run> runs;
    };
    static constexpr int Width = 128, Height = 32;
    using Image = std::array<std::uint32_t, Width * Height>;
    using Polygons = std::vector<dream::render::Polygon>;

    void replace_strip(dream::render::Frame& frame, Polygons& list, Polygons::iterator at,
                       Device device, Prompt kind) {
        const auto anchor = *at;
        const auto origin = frame.vertices[anchor.first];
        Polygons replacement;
        append_badge(frame, replacement, anchor, origin.x, origin.y, origin.z, device, kind);
        const auto insert_at = list.erase(at);
        list.insert(insert_at, replacement.begin(), replacement.end());
    }

    void append_badge(dream::render::Frame& frame, Polygons& list,
                      const dream::render::Polygon& anchor, float left, float top, float depth,
                      Device device, Prompt kind) {
        const auto label = binding_label(device, kind);
        auto& badge = badges_[static_cast<unsigned>(kind)];
        if (label != badge.label || device != badge.device)
            make_badge(badge, device, kind, label);
        // Keep the badge in the source panel's translucent list and at its depth.
        list.reserve(list.size() + badge.runs.size());
        for (const auto& run : badge.runs) {
            auto polygon = anchor;
            polygon.first = static_cast<std::uint32_t>(frame.vertices.size());
            polygon.pcw &= ~8u; // Disable texturing for the project-authored artwork.
            polygon.tcw = 0;
            const float x = left + static_cast<float>(run.x);
            const float right = x + static_cast<float>(run.width);
            const float y = top + static_cast<float>(run.y);
            const float bottom = y + static_cast<float>(run.height);
            frame.vertices.insert(frame.vertices.end(), {
                {x, y, depth, 0, 0, run.argb, 0}, {x, bottom, depth, 0, 0, run.argb, 0},
                {right, y, depth, 0, 0, run.argb, 0}, {right, bottom, depth, 0, 0, run.argb, 0}
            });
            list.push_back(polygon);
        }
    }

    static std::string short_binding(const dream::render::Binding& binding, Device device) {
        if (!binding.bound())
            return {};
        const auto& code = binding.code;
        if (device == Device::Xbox) {
            constexpr std::array pairs{
                std::pair{"leftshoulder", "LB"}, std::pair{"rightshoulder", "RB"},
                std::pair{"lefttrigger", "LT"}, std::pair{"righttrigger", "RT"},
                std::pair{"leftstick", "L3"}, std::pair{"rightstick", "R3"},
                std::pair{"dpup", "D UP"}, std::pair{"dpdown", "D DOWN"},
                std::pair{"dpleft", "D LEFT"}, std::pair{"dpright", "D RIGHT"},
                std::pair{"start", "MENU"}, std::pair{"back", "VIEW"}
            };
            for (const auto& [name, text] : pairs)
                if (code == name)
                    return text;
        }
        if (code == "Return") return "ENTER";
        if (code == "Escape") return "ESC";
        const auto label = binding.label();
        return label.size() <= 11 ? label : "UNLISTED";
    }

    static std::string binding_label(Device& device, Prompt kind) {
        using dream::render::PadControl;
        const bool back = kind == Prompt::Exit || kind == Prompt::Cancel || kind == Prompt::Back;
        const bool confirm = kind == Prompt::Pass || kind == Prompt::Read;
        const auto action = back ? PadControl::B : confirm ? PadControl::A : PadControl::X;
        const auto mask = back ? dream::maple::kB : confirm ? dream::maple::kA : dream::maple::kX;
        const auto& input = dream::prompt::input;
        if (device == Device::Mouse) {
            constexpr std::array names{"LMB", "RMB", "MMB", "WU", "WD"};
            const unsigned count = (kind == Prompt::Exit || kind == Prompt::Cancel) ? 3u : names.size();
            for (unsigned i = 0; i < count; ++i)
                if (input.mouse_buttons[i] == mask)
                    return names[i];
            device = Device::Keyboard;
        }
        const auto& profile = device == Device::Xbox ? input.bindings->gamepad : input.bindings->keyboard;
        auto first = short_binding(profile.slot(action, 0), device);
        const auto second = short_binding(profile.slot(action, 1), device);
        if (first.empty())
            first = second;
        else if (kind != Prompt::Skip && kind != Prompt::Cancel && !second.empty() && first != second &&
                 first.size() + second.size() <= (kind == Prompt::Exit ? 7u : 4u))
            first += " / " + second;
        if (kind == Prompt::Skip || kind == Prompt::Cancel) {
            if (first == "SPACE") return "SPC";
            if (first == "ENTER") return "ENT";
            if (first == "ESCAPE") return "ESC";
            if (first.empty()) return "--";
        }
        return first.empty() ? "UNBOUND" : first;
    }

    static void disk(Image& image, int x, int y, int radius, std::uint32_t rgba) {
        for (int row = -radius; row <= radius; ++row)
            for (int col = -radius; col <= radius; ++col)
                if (col * col + row * row <= radius * radius)
                    image[static_cast<std::size_t>((y + row) * Width + x + col)] = rgba;
    }

    void make_badge(Badge& badge, Device device, Prompt kind, const std::string& label) {
        using dream::render::draw_text;
        using dream::render::fill_rect;
        Image image{};
        auto box = [&](int x, int y, int w, int h, std::uint32_t rgba) {
            fill_rect(image.data(), Width, Width, Height, x, y, w, h, rgba);
        };
        auto text = [&](int x, int y, std::string_view content, unsigned scale) {
            draw_text(image.data(), Width, Width, Height, x, y, content, {0xFFEFF5FFu, 0, scale});
        };
        const auto face = device == Device::Xbox && (label == "A" || label == "B" ||
                          label == "X" || label == "Y");
        const std::uint32_t face_color = label == "A" ? 0xFF377B28u : label == "B" ? 0xFF222BB5u :
                                    label == "X" ? 0xFF9D5928u : 0xFF266296u;
        if (kind == Prompt::Skip || kind == Prompt::Cancel) {
            if (face) {
                disk(image, 12, 12, 10, 0xFFBBC8D4u);
                disk(image, 12, 12, 8, face_color);
                text(8, 5, label, 2);
            } else {
                box(0, 4, 24, 16, 0xFF899996u);
                box(1, 5, 22, 14, 0xFF3F4E44u);
                const auto width = static_cast<int>(dream::render::text_width(label, 1));
                // Compress longer key names only inside the icon's own layout slot.
                // The surrounding phase text is a separate texture and stays in place.
                const int x = width <= 24 ? (24 - width) / 2 : 0;
                Image label_image{};
                draw_text(label_image.data(), Width, Width, Height, 0, 0, label,
                          {device == Device::Mouse ? 0xFF6AE5FFu : 0xFFEFF5FFu, 0, 1});
                const int drawn_width = std::min(width, 22);
                for (int y = 0; y < 7; ++y)
                    for (int col = 0; col < drawn_width; ++col)
                        if (const auto pixel = label_image[static_cast<std::size_t>(
                                y * Width + col * width / drawn_width)])
                            image[static_cast<std::size_t>((y + 9) * Width + x + col)] = pixel;
            }
        } else if (kind == Prompt::Pass) {
            box(1, 2, 82, 28, 0xFF5F97BDu);
            box(2, 3, 80, 26, 0xFF293529u);
            text(51, 12, "Pass", 1);
            if (face) {
                disk(image, 23, 16, 10, 0xFFBBC8D4u);
                disk(image, 23, 16, 8, face_color);
                text(19, 9, label, 2);
            } else {
                box(4, 6, 42, 20, 0xFF899996u);
                box(5, 7, 40, 18, 0xFF3F4E44u);
                const auto scale = label.size() <= 3 ? 2u : 1u;
                const auto width = static_cast<int>(dream::render::text_width(label, scale));
                if (width <= 40)
                    text(25 - width / 2, scale == 2 ? 9 : 13, label, scale);
                else
                    text(16, 13, "KEY", 1);
            }
        } else {
            box(4, 2, 120, 28, 0xFF5F97BDu);
            box(5, 3, 118, 26, 0xFF293529u);
            box(5, 3, 118, 1, 0xFFC6E0F2u);
            if (kind == Prompt::Exit)
                text(70, 9, "Exit", 2);
            else if (kind == Prompt::Read)
                text(64, 13, "Read text", 1);
            else
                text(70, 9, "Back", 2);
            if (face) {
                disk(image, 34, 16, 11, 0xFFBBC8D4u);
                disk(image, 34, 16, 9, face_color);
                text(30, 9, label, 2);
            } else if (device == Device::Mouse) {
                box(13, 7, 14, 18, 0xFFEDF4EDu);
                box(14, 8, 12, 16, 0xFF5C7065u);
                if (label == "LMB") box(14, 8, 5, 7, 0xFF6AE5FFu);
                if (label == "RMB") box(21, 8, 5, 7, 0xFF6AE5FFu);
                box(19, 9, 2, 5, label == "MMB" ? 0xFF6AE5FFu : 0xFFE8ECECu);
                text(33, 13, label, 1);
            } else {
                const auto scale = label.size() <= 4 ? 2u : 1u;
                const int pixels = static_cast<int>(dream::render::text_width(label, scale));
                const int x = 35 - pixels / 2;
                box(x - 3, 6, pixels + 5, 20, 0xFF899996u);
                box(x - 2, 7, pixels + 3, 18, 0xFF3F4E44u);
                text(x, scale == 2 ? 9 : 13, label, scale);
            }
        }
        auto& runs_ = badge.runs;
        runs_.clear();
        for (int y = 0; y < Height; ++y) {
            for (int x = 0; x < Width;) {
                const auto color = image[static_cast<std::size_t>(y * Width + x)];
                int end = x + 1;
                while (end < Width && image[static_cast<std::size_t>(y * Width + end)] == color)
                    ++end;
                if (color) {
                    const auto argb = (color & 0xFF00FF00u) | ((color & 0xFFu) << 16) | ((color >> 16) & 0xFFu);
                    auto same = std::find_if(runs_.rbegin(), runs_.rend(), [&](const Run& r) {
                        return r.y + r.height == y && r.x == x && r.width == end - x && r.argb == argb;
                    });
                    if (same == runs_.rend())
                        runs_.push_back({x, y, end - x, 1, argb});
                    else
                        ++same->height;
                }
                x = end;
            }
        }
        badge.device = device;
        badge.label = label;
    }

    std::array<Badge, 6> badges_{};
};

} // namespace mtg
