#pragma once

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <future>
#include <string>
#include <vector>

#ifdef DREAM_WITH_AUDIO
#include <SDL3/SDL.h>
#endif

#include "dream/render/display_list.h"
#include "dream/render/overlay.h"
#include "dream/runtime/host_ext.h"
#include "dream/runtime/system.h"
#include "dreamcomp/port.h"
#include "dreamcomp/settings.h"

namespace mtg {

class PracticePaysOff final : public dream::host::Extension {
public:
    const char* name() const override { return "Local trophies"; }

    void adjust_args(std::vector<std::string>& args) override {
        const auto has = [&](const char* flag) {
            return std::find(args.begin() + 1, args.end(), flag) != args.end();
        };
        // Regression playback must never earn a trophy in an ordinary profile.
        eligible_ = !has("--press") && !has("--unthrottled") &&
                    !has("--interpret") && !has("--replay") && !has("--replay-only") &&
                    !has("--replay-self-check");
        audio_allowed_ = !has("--no-audio");
    }

    void on_start(dream::System&) override {
        const auto& settings = dreamcomp::settings();
        if (!eligible_ || !dream::host::host_controls().quit || settings.file().empty())
            return;
        receipt_ = settings.file().parent_path() / "Local trophies" / "v1" / "practice-pays-off";
        std::error_code error;
        earned_ = std::filesystem::is_directory(receipt_, error);
        if (earned_)
            std::puts("trophy: Practice Pays Off already earned");
    }

    void on_vblank(dream::System& system) override {
        update_pending();
        if (earned_ || receipt_.empty() || pending_.valid())
            return;

        auto& ram = system.memory;
        const auto selector = ram.read16(0x8C273E60);
        if (selector == 0x24) {
            // Title-screen attract mode reuses DUEL but never represents a player's match.
            saw_live_training_ = false;
            return;
        }

        // The English v1.2 QUEST reward chooser uses these two fields for
        // Yagoche Training. Campaign and Training share the human duel selector.
        const bool trainer = ram.read8(0x8C273631) == 0 && ram.read8(0x8C273632) == 0x12;
        if (selector == 0x21 && trainer &&
            ram.read32(0x8C2811F0) == 0x8C27B4D0 &&
            ram.read32(0x8C27B600) == 0x8C2774F8) {
            if (ram.read8(0x8C273A5E) == 0)
                saw_live_training_ = true;
            return;
        }
        if (selector != 0x42 || !trainer) {
            saw_live_training_ = false;
            return;
        }
        // A transient DUEL result isn't final. Wait for the QUEST win reward
        // overlay to load, and exclude any additional result or resignation bits.
        if (ram.read32(0x8C27CA44) != 0x8C017D7A ||
            ram.read32(0x8C2870D4) != 0x8C273E60)
            return;

        const bool award = saw_live_training_ && ram.read8(0x8C273A5E) == 2;
        saw_live_training_ = false;
        if (!award)
            return;

        try {
            pending_ = std::async(std::launch::async, [receipt = receipt_] {
                std::error_code error;
                std::filesystem::create_directories(receipt.parent_path(), error);
                if (error)
                    return WriteResult::Failed;
                // The empty versioned receipt directory is the entire record.
                // Its atomic creation prevents partial records and duplicate notices
                // when two processes happen to use the same profile.
                if (std::filesystem::create_directory(receipt, error))
                    return WriteResult::Created;
                return !error && std::filesystem::is_directory(receipt, error)
                           ? WriteResult::AlreadyEarned : WriteResult::Failed;
            });
        } catch (const std::system_error&) {
            std::fputs("trophy: could not start the local receipt writer\n", stderr);
        }
    }

    void on_stop(dream::System&, const char*) override {
        // The guest has stopped. Finish a queued local write before process exit.
        if (pending_.valid())
            complete_write(false);
#ifdef DREAM_WITH_AUDIO
        if (stream_) {
            SDL_DestroyAudioStream(stream_);
            stream_ = nullptr;
        }
#endif
    }

    void on_frame(dream::render::Frame& frame) override {
        if (Clock::now() >= toast_until_)
            return;
        const auto& rects = badge();
        auto& list = frame.lists[static_cast<unsigned>(dream::render::ListType::Translucent)];
        list.reserve(list.size() + rects.size());
        frame.vertices.reserve(frame.vertices.size() + rects.size() * 4);
        for (const auto& rect : rects) {
            // This is a separate untextured draw, above the guest reward UI.
            dream::render::Polygon p{};
            p.first = static_cast<std::uint32_t>(frame.vertices.size());
            p.count = 4;
            p.pcw = 0x828C0002u;
            p.isp = 0xC8800000u;
            p.tsp = 0x949004E2u;
            const float x = 350.f + static_cast<float>(rect.x);
            const float y = 402.f + static_cast<float>(rect.y);
            const float right = x + static_cast<float>(rect.width);
            const float bottom = y + static_cast<float>(rect.height);
            constexpr float z = 10.f;
            frame.vertices.insert(frame.vertices.end(), {
                {x, y, z, 0, 0, rect.argb, 0}, {x, bottom, z, 0, 0, rect.argb, 0},
                {right, y, z, 0, 0, rect.argb, 0}, {right, bottom, z, 0, 0, rect.argb, 0}
            });
            list.push_back(p);
        }
    }

private:
    using Clock = std::chrono::steady_clock;
    enum class WriteResult { Created, AlreadyEarned, Failed };
    struct Rect { int x, y, width, height; std::uint32_t argb; };

    void update_pending() {
        if (pending_.valid() &&
            pending_.wait_for(std::chrono::seconds(0)) == std::future_status::ready)
            complete_write(true);
#ifdef DREAM_WITH_AUDIO
        if (stream_ && Clock::now() >= sound_until_) {
            SDL_DestroyAudioStream(stream_);
            stream_ = nullptr;
        }
#endif
    }

    void complete_write(bool notify) {
        WriteResult result;
        try {
            result = pending_.get();
        } catch (const std::exception&) {
            result = WriteResult::Failed;
        }
        if (result == WriteResult::Failed) {
            std::fputs("trophy: could not save Practice Pays Off in the local profile\n", stderr);
            return;
        }
        earned_ = true;
        if (result != WriteResult::Created)
            return;
        std::puts("trophy: unlocked Practice Pays Off");
        if (!notify)
            return;
        const auto& settings = dreamcomp::settings();
        if (settings.get_bool("trophy_popups", true))
            toast_until_ = Clock::now() + std::chrono::seconds(5);
#ifdef DREAM_WITH_AUDIO
        if (audio_allowed_ && settings.get_bool("trophy_chime", true))
            play_chime(std::clamp(settings.get_int("volume", 100), 0, 100));
#endif
    }

#ifdef DREAM_WITH_AUDIO
    void play_chime(int volume) {
        // The game's output must already be up. The chime never opens audio in
        // a muted or headless run, and uses the same master-volume preference.
        if (volume == 0 || !(SDL_WasInit(SDL_INIT_AUDIO) & SDL_INIT_AUDIO))
            return;
        constexpr int rate = 24000;
        constexpr float pi = 3.14159265f;
        constexpr std::array frequencies{523.25f, 659.25f, 783.99f, 1046.50f};
        std::array<float, rate / 2> samples{};
        for (std::size_t n = 0; n < frequencies.size(); ++n) {
            for (unsigned i = 0; i < rate / 4; ++i) {
                const float t = static_cast<float>(i) / rate;
                const auto position = n * (rate / 16) + i;
                const float envelope = std::min(1.f, 300.f * t) *
                                       (1.f - 4.f * t) * (1.f - 4.f * t);
                const float phase = 2.f * pi * frequencies[n] * t;
                samples[position] += (std::sin(phase) + .19f * std::sin(2.f * phase)) *
                                     envelope * (.12f * static_cast<float>(volume) / 100.f);
            }
        }
        const SDL_AudioSpec spec{SDL_AUDIO_F32, 1, rate};
        stream_ = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, nullptr, nullptr);
        if (!stream_)
            return;
        if (!SDL_PutAudioStreamData(stream_, samples.data(), static_cast<int>(sizeof samples)) ||
            !SDL_ResumeAudioStreamDevice(stream_)) {
            SDL_DestroyAudioStream(stream_);
            stream_ = nullptr;
            return;
        }
        std::puts("trophy: chime queued");
        sound_until_ = Clock::now() + std::chrono::seconds(1);
    }
#endif

    static const std::vector<Rect>& badge() {
        static const auto artwork = [] {
            constexpr int width = 272, height = 50;
            constexpr std::uint32_t gold = 0xFF61BCF1u;
            std::array<std::uint32_t, width * height> image{};
            const auto box = [&](int x, int y, int w, int h, std::uint32_t color) {
                dream::render::fill_rect(image.data(), width, width, height, x, y, w, h, color);
            };
            box(0, 0, width, height, gold);
            box(1, 1, width - 2, height - 2, 0xFF301F18u);
            box(4, 4, 37, 42, 0xFF4A3025u);
            // Original pixel-art badge, drawn from solid shapes in the port.
            box(10, 12, 27, 10, 0xFF3C76B6u);
            box(12, 14, 23, 6, 0xFF4A3025u);
            box(15, 9, 17, 15, gold);
            box(18, 24, 11, 4, gold);
            box(22, 28, 3, 6, gold);
            box(16, 34, 15, 3, 0xFF3C76B6u);
            box(16, 10, 15, 2, 0xFFB2E6FFu);
            dream::render::draw_text(image.data(), width, width, height, 48, 8,
                                     "BRONZE TROPHY", {gold, 0, 1});
            dream::render::draw_text(image.data(), width, width, height, 48, 24,
                                     "Practice Pays Off", {0xFFF5F4FFu, 0, 2});
            std::vector<Rect> rows;
            for (int y = 0; y < height; ++y) {
                for (int x = 0; x < width;) {
                    const auto color = image[static_cast<std::size_t>(y * width + x)];
                    int end = x + 1;
                    while (end < width && image[static_cast<std::size_t>(y * width + end)] == color)
                        ++end;
                    const auto argb = (color & 0xFF00FF00u) |
                                      ((color & 0xFFu) << 16) | ((color >> 16) & 0xFFu);
                    const auto previous = std::find_if(rows.rbegin(), rows.rend(), [&](const Rect& rect) {
                        return rect.x == x && rect.width == end - x && rect.argb == argb &&
                               rect.y + rect.height == y;
                    });
                    if (previous == rows.rend())
                        rows.push_back({x, y, end - x, 1, argb});
                    else
                        ++previous->height;
                    x = end;
                }
            }
            return rows;
        }();
        return artwork;
    }

    std::filesystem::path receipt_;
    std::future<WriteResult> pending_;
    bool eligible_ = false;
    bool audio_allowed_ = false;
    bool earned_ = false;
    bool saw_live_training_ = false;
    Clock::time_point toast_until_{};
#ifdef DREAM_WITH_AUDIO
    SDL_AudioStream* stream_ = nullptr;
    Clock::time_point sound_until_{};
#endif
};

}  // namespace mtg
