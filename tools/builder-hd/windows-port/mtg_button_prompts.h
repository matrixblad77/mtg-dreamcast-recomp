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
#include "mtg_pad_family.h"
#include "dream/runtime/maple/maple.h"
#include "dreamcomp/port.h"
#include "dream/render/texture_pack.h"
#include "dream/render/texture.h"
#include "dreamcomp/settings.h"

namespace mtg {

class ButtonPrompts final : public dream::host::Extension {
public:
    const std::uint8_t* video = nullptr;
    bool name_dialog = false;
    void label_alphabets(dream::render::Frame& frame) {
        using namespace dream::render;
        auto& list = frame.lists[static_cast<unsigned>(ListType::Translucent)];
        for (size_t i = list.size(); i-- > 0;) {
            auto p = list[i];
            if (p.count != 4 || !(p.pcw & 8) || p.first + 4 > frame.vertices.size()) continue;
            auto v = frame.vertices[p.first];
            auto end = frame.vertices[p.first+3];
            if (v.x < 25 || v.x > 27 || end.x-v.x < 47 || end.x-v.x > 49 ||
                end.y-v.y < 47 || end.y-v.y > 49) continue;
            bool hira = v.y >= 215 && v.y <= 217;
            if (!hira && !(v.y >= 277 && v.y <= 279)) continue;
            std::array<std::uint32_t, 32*24> image{};
            image.fill(0xff134353);
            draw_text(image.data(),32,32,24,4,8,hira?"JP 1":"JP 2",{0xffffdf99,0,1});
            Polygons additions;
            p.pcw &= ~8u;
            p.tcw = 0;
            for (int row=0; row<24; ++row) {
                for (int col=0; col<32;) {
                    const auto ink = image[32*row+col];
                    int next = col+1;
                    while(next<32 && image[32*row+next]==ink) ++next;
                    const float x=v.x+8+static_cast<float>(col), right=v.x+8+static_cast<float>(next), y=v.y+12+static_cast<float>(row);
                    p.first=static_cast<std::uint32_t>(frame.vertices.size());
                    frame.vertices.insert(frame.vertices.end(), {
                        {x,y,v.z,0,0,ink,0},{x,y+1,v.z,0,0,ink,0},
                        {right,y,v.z,0,0,ink,0},{right,y+1,v.z,0,0,ink,0}});
                    additions.push_back(p);
                    col=next;
                }
            }
            list.insert(list.begin()+i+1,additions.begin(),additions.end());
        }
    }

    bool deck_active = false;
    bool duel_active = false;
    const char* name() const override { return "Game button prompts"; }

    void on_frame(dream::render::Frame& frame) override {
        if (name_dialog) label_alphabets(frame);
        if (!dream::prompt::input.bindings)
            return;
        const auto mode = dreamcomp::settings().get("button_prompts", "auto");
        if (mode == "dreamcast")
            return;

        auto device = dream::prompt::input.device;
        if (mode == "xbox")
            device = Device::Xbox;
        else if (mode == "keyboard_mouse" && device != Device::Mouse)
            device = Device::Keyboard;
        if (device == Device::OtherController && primary_family == PadFamily::Native)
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

        if (prompt_family(device) != PadFamily::Native && video) {
            // Match only standalone prompt quads. Small VQ uses a partial codebook,
            // so identify the 64-square sheet by its 1024 native index bytes.
            using namespace dream::render;
            for (size_t i = list.size(); i-- > 0;) {
                const auto p = list[i];
                if (p.count != 4 || !(p.pcw & 8) || p.first + 4 > frame.vertices.size()) continue;
                const auto* v = &frame.vertices[p.first];
                if (v[3].x <= v[0].x || v[3].y <= v[0].y) continue;
                TextureInfo info;
                if (!describe_texture(p.tcw, p.tsp, 0, info) || !info.vq ||
                    info.width != 64 || info.height != 64 || info.mipmapped ||
                    info.address > (8u << 20) - 3072) continue;
                const auto key = xxh64(video + info.address + 2048, 1024);
                auto cell = [&](float x, float y, float w, float height) {
                    return v[0].u*64 == x && v[0].v*64 == y &&
                           v[3].u*64 == x+w && v[3].v*64 == y+height;
                };
                Prompt kind;
                if (v[3].x-v[0].x != (v[3].u-v[0].u)*64 || v[3].y-v[0].y != (v[3].v-v[0].v)*64) continue;
                if (key == 0xef9c7c5ad4cef2a9ULL) {
                    if (cell(0,0,24,24)) kind=Prompt::A;
                    else if (cell(24,0,24,24)) kind=Prompt::B;
                    else if (cell(0,24,24,24)) kind=Prompt::X;
                    else if (cell(24,24,24,24)) kind=Prompt::Y;
                    else continue;
                    // Leave the existing Skip draw until Pass has also been processed.
                    if (duel_active && kind==Prompt::X && matches(p,0x949004DBu,0x400A5B00u)
                        && v[0].y==412 && v[3].y==436 && v[0].x>=260 && v[3].x<=610
                        && v[3].x-v[0].x==24) continue;
                } else if (key == 0x1cc12cc18cd27ca8ULL) {
                    if (cell(0,0,36,20)) kind=Prompt::LT;
                    else if (cell(0,20,36,20)) kind=Prompt::RT;
                    else continue;
                } else if (key == 0xccb1c950cd182f03ULL) {
                    if (cell(0,28,56,20)) kind=Prompt::Start;
                    else if (cell(0,0,24,24)) kind=Prompt::Dpad;
                    else if (cell(24,0,24,24)) kind=Prompt::Stick;
                    else continue;
                } else continue;
                replace_strip(frame,list,list.begin()+i,device,kind);
            }
        }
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
    enum class Prompt { Exit, Pass, Skip, Cancel, Read, Back, A, B, X, Y, LT, RT, Start, Dpad, Stick, Count };
    struct Run { int x, y, width, height; std::uint32_t argb; };
    struct Badge {
        Device device = Device::OtherController;
        PadFamily family = PadFamily::Native;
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
        if (label != badge.label || device != badge.device || badge.family != prompt_family(device))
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
        if (prompt_family(device) != PadFamily::Native) {
            const auto family = prompt_family(device);
            // SDL gamepad bindings are physical positions (south, east, west, north).
            // Translate the bound button, not the original Dreamcast action.
            if (family == PadFamily::Switch) {
                if (code == "a") return "B";
                if (code == "b") return "A";
                if (code == "x") return "Y";
                if (code == "y") return "X";
                if (code == "leftshoulder") return "L";
                if (code == "rightshoulder") return "R";
                if (code == "lefttrigger") return "ZL";
                if (code == "righttrigger") return "ZR";
                if (code == "start") return "+";
                if (code == "back") return "-";
            } else if (family == PadFamily::PS4 || family == PadFamily::PS5) {
                if (code == "leftshoulder") return "L1";
                if (code == "rightshoulder") return "R1";
                if (code == "lefttrigger") return "L2";
                if (code == "righttrigger") return "R2";
                if (code == "leftstick") return "L3";
                if (code == "rightstick") return "R3";
                if (code == "start") return "OPT";
                if (code == "back") return family == PadFamily::PS4 ? "SHARE" : "CREATE";
            }
            if (code=="leftx" || code=="rightx" || code=="lefty" || code=="righty") {
                std::string stick = code.front()=='l' ? "LS" : "RS";
                return stick + (code.back()=='x' ? (binding.sign<0 ? "L" : "R") :
                                                    (binding.sign<0 ? "U" : "D"));
            }
            constexpr std::array pairs{
                std::pair{"leftshoulder", "LB"}, std::pair{"rightshoulder", "RB"},
                std::pair{"lefttrigger", "LT"}, std::pair{"righttrigger", "RT"},
                std::pair{"leftstick", "LS"}, std::pair{"rightstick", "RS"},
                std::pair{"dpup", "D-U"}, std::pair{"dpdown", "D-D"},
                std::pair{"dpleft", "D-L"}, std::pair{"dpright", "D-R"},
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
        if (kind==Prompt::Dpad || kind==Prompt::Stick) return "direction";
        if (kind >= Prompt::A) {
            constexpr PadControl controls[]{PadControl::A,PadControl::B,PadControl::X,PadControl::Y,
                PadControl::LeftTrigger,PadControl::RightTrigger,PadControl::Start};
            auto control=controls[static_cast<unsigned>(kind)-static_cast<unsigned>(Prompt::A)];
            for (unsigned slot : {0u,1u}) {
                auto name=short_binding(dream::prompt::input.bindings->gamepad.slot(control,slot),device);
                if (!name.empty()) return name;
            }
            return "--";
        }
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
        const auto& profile = prompt_family(device) != PadFamily::Native ? input.bindings->gamepad : input.bindings->keyboard;
        auto first = short_binding(profile.slot(action, 0), device);
        const auto second = short_binding(profile.slot(action, 1), device);
        if (first.empty())
            first = second;
        else if (prompt_family(device) == PadFamily::Native && kind != Prompt::Skip && kind != Prompt::Cancel && !second.empty() && first != second &&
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
        const auto face = prompt_family(device) != PadFamily::Native && (label == "A" || label == "B" ||
                          label == "X" || label == "Y");
        // Graphite key caps, bright Xbox legends. The renderer consumes ABGR.
        auto cap = [&](int x,int y,int radius=11) {
            disk(image,x,y,radius,0xFF111012u);
            disk(image,x,y-1,radius-1,0xFF958B84u);
            disk(image,x,y,radius-1,0xFF242020u);
            disk(image,x,y-1,8,0xFF34302Eu);
            const auto family = prompt_family(device);
            constexpr auto white = 0xFFF8F8F8u;
            if (family == PadFamily::PS4 || family == PadFamily::PS5) {
                const auto ink = family == PadFamily::PS5 ? white :
                    label == "A" ? 0xFFFFB083u : label == "B" ? 0xFF787AFFu :
                    label == "X" ? 0xFFE995FFu : 0xFFC7F378u;
                if (label == "A") {
                    for (int i=-5; i<=4; ++i) {
                        box(x+i,y+i,2,2,ink);
                        box(x+i,y-i-1,2,2,ink);
                    }
                } else if (label == "B") {
                    disk(image,x,y,6,ink);
                    disk(image,x,y,4,0xFF34302Eu);
                } else if (label == "X") {
                    box(x-5,y-5,11,11,ink);
                    box(x-3,y-3,7,7,0xFF34302Eu);
                } else {
                    for (int i=0; i<10; ++i) {
                        box(x-i/2-1,y-5+i,3,1,ink);
                        box(x+i/2-1,y-5+i,3,1,ink);
                    }
                    box(x-5,y+4,11,2,ink);
                }
                return;
            }
            if (family == PadFamily::Switch) {
                text(x-5,y-7,label,2);
                return;
            }
            const auto ink = label=="A" ? 0xFF71EF82u : label=="B" ? 0xFF666BFFu :
                             label=="X" ? 0xFFFFB44Cu : 0xFF4BDBFFu;
            draw_text(image.data(),Width,Width,Height,x-5,y-7,label,{ink,0,2});
        };
        const bool direction = prompt_family(device) != PadFamily::Native && label.size()==3 &&
            (label.starts_with("D-") || label.starts_with("LS") || label.starts_with("RS")) &&
            label.find_last_of("LRUD")==2;
        auto directional = [&](int x, int y, bool small=false) {
            int dx = (label[2]=='R') - (label[2]=='L');
            int dy = (label[2]=='D') - (label[2]=='U');
            const int radius = small ? 9 : 11;
            constexpr auto highlight = 0xFF49DBFFu;
            disk(image,x,y,radius,0xFF111011u);
            disk(image,x,y,radius-1,0xFF55504Au);
            if (label[0]=='D') {
                int r = radius-2;
                box(x-r,y-3,2*r+1,7,0xFF191818u);
                box(x-3,y-r,7,2*r+1,0xFF191818u);
                box(x+dx*(r-2)-2,y+dy*(r-2)-2,5,5,highlight);
            } else {
                const int cx=x-dx*2, cy=y-dy*2;
                disk(image,x-dx*4,y-dy*4,6,0xFF100F10u);
                disk(image,cx,cy,6,0xFFCEC7BFu);
                disk(image,cx,cy,5,0xFF292421u);
                text(cx-2,cy-3,label.substr(0,1),1);
            }
            // Point outwards, leaving the stick letter or centre of the cross clear.
            for (int n=0;n<=4;++n) {
                int cx=x+dx*(radius-n), cy=y+dy*(radius-n);
                box(cx-(dy ? n:0),cy-(dx ? n:0),dy ? 2*n+1:1,dx ? 2*n+1:1,highlight);
            }
        };
        if (face && kind>=Prompt::LT) {
            cap(kind==Prompt::Start ? 28 : 18,10,9);
        } else if (direction && kind>=Prompt::LT) {
            directional(kind==Prompt::Start ? 28 : 18,10,true);
        } else if (kind==Prompt::Dpad || kind==Prompt::Stick) {
            disk(image,12,12,11,0xFF161414u);
            disk(image,12,11,10,0xFF827B76u);
            disk(image,12,12,9,0xFF363330u);
            if (kind==Prompt::Dpad) {
                box(9,3,6,18,0xFFE8E4E2u);
                box(3,9,18,6,0xFFE8E4E2u);
                box(10,10,4,4,0xFFB2AEACu);
            } else {
                disk(image,12,12,7,0xFF181719u);
                disk(image,12,10,7,0xFFDAD4D1u);
                disk(image,12,10,6,0xFF44403Eu);
            }
        } else if (kind >= Prompt::LT) {
            const int w = kind==Prompt::Start ? 56 : 36;
            box(1,1,w-2,18,0xFFCDC6C2u);
            box(2,2,w-4,16,0xFF262323u);
            if (label=="+" || label=="-") {
                box(w/2-6,9,13,3,0xFFFFFFFFu);
                if (label=="+") box(w/2-1,4,3,13,0xFFFFFFFFu);
            } else if (label=="MENU") {
                for (int y : {5,9,13}) box(w/2-7,y,14,2,0xFFFFFFFFu);
            } else {
                auto scale=label.size()<=2 ? 2u : 1u;
                int width=static_cast<int>(dream::render::text_width(label,scale));
                text(width>w-4 ? 9 : (w-width)/2,scale==2 ? 3 : 6,width>w-4 ? (label=="CREATE" ? "CRE" : "...") : label,scale);
            }
        } else if (kind == Prompt::Skip || kind == Prompt::Cancel || kind>=Prompt::A) {
            if (direction) {
                directional(12,12);
            } else if (face) {
                cap(12,12);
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
            if (direction) {
                directional(23,16);
            } else if (face) {
                cap(23,16);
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
            if (direction) {
                directional(34,16);
            } else if (face) {
                cap(34,16);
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
        badge.family = prompt_family(device);
        badge.label = label;
    }

    std::array<Badge, static_cast<unsigned>(Prompt::Count)> badges_{};
};

} // namespace mtg
