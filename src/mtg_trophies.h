#pragma once

#include "mtg_trophy_rules.h"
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

class LocalTrophies final : public dream::host::Extension {
public:
    using MapReader = std::uint32_t (*)(dream::System&);
    explicit LocalTrophies(MapReader map) : map_(map) {}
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
        root_ = trophies::receipts(settings.file());
        earned_ = trophies::read(root_);
        eligibility_ = {};
        tutorials_.reset();
        starter_ = {};
        editor_ = {};
        town_ = {};
        queued_decks_ = {};
        campaign_ = {};
        notifications_.reset();
        toast_until_ = {};
    }

    template<class Ram>
    void on_tutorial_poll(Ram& ram, std::uint32_t return_address) {
        if (root_.empty() || (earned_[trophies::ADuelistsFirstDay] && earned_[trophies::ColorScholar]))
            return;
        if ((return_address & 0x1FFFFFFFu) != 0x0C28A11C) return;
        queued_lessons_ |= tutorials_.poll(
            ram, return_address, dreamcomp::settings().get_bool(trophies::enabled_setting, true));
    }

    template<class Ram>
    void on_starter_picker(Ram& ram) {
        if (!root_.empty() && !earned_[trophies::PickAColor])
            starter_.picker(ram, dreamcomp::settings().get_bool(trophies::enabled_setting, true));
    }

    template<class Ram>
    void on_deck_save(Ram& ram, unsigned caller, unsigned destination) {
        if (!root_.empty() && (!earned_[trophies::PaperAndPlans] || !earned_[trophies::ADeckOfYourOwn]))
            editor_.saved(ram, caller, destination,
                          dreamcomp::settings().get_bool(trophies::enabled_setting, true), queued_decks_);
    }

    void on_vblank(dream::System& system) override {
        if (root_.empty()) return;
        update_pending();
        if (!pending_.valid() && Clock::now() >= toast_until_ && notifications_.any())
            notify_next();
        if (trophies::publishable(~earned_).none()) return;
        const bool enabled = dreamcomp::settings().get_bool(trophies::enabled_setting, true);
        if (!trophies::lesson_playing(system.memory))
            tutorials_.reset();
        else if (!enabled)
            tutorials_.disable();
        if (!earned_[trophies::PaperAndPlans] || !earned_[trophies::ADeckOfYourOwn])
            editor_.sample(system.memory, enabled);
        queued_ |= trophies::publishable(eligibility_.sample(system.memory, enabled, &queued_decks_)) & ~earned_;
        if (earned_[trophies::ReadyForRematch]) queued_decks_.opposing = 0;
        if (earned_[trophies::ThreeWaysToWin]) queued_decks_.training = 0;
        if (earned_[trophies::ADeckOfYourOwn]) queued_decks_.victory = 0;
        if (!earned_[trophies::OutsideTheGates])
            queued_ |= town_.sample(system.memory, enabled, [&] { return map_(system) != 0; });
        queued_ |= trophies::publishable(starter_.sample(system.memory, enabled)) & ~earned_;
        if (!earned_[trophies::StonesAlongTheWay] ||
            (trophies::catalog[trophies::AJourneysEnd].live && !earned_[trophies::AJourneysEnd]))
            queued_ |= trophies::publishable(campaign_.sample(system.memory, enabled)) & ~earned_;
        if (enabled && trophies::catalog[trophies::DreamcastPlaneswalker].live &&
            !earned_[trophies::DreamcastPlaneswalker] && trophies::platinum_qualified(earned_))
            queued_.set(trophies::DreamcastPlaneswalker);
        if ((queued_.any() || queued_lessons_.any() || queued_decks_.any()) && !pending_.valid()) start_write();
    }

    void start_write() {
        try {
            pending_ = std::async(std::launch::async, trophies::commit_progress, root_, queued_, queued_lessons_, queued_decks_);
            writing_ = queued_;
            writing_lessons_ = queued_lessons_;
            queued_.reset();
            queued_lessons_.reset();
            queued_decks_ = {};
        } catch (const std::system_error&) {
            std::fputs("trophy: could not start receipt writer\n", stderr);
            queued_.reset();
            queued_lessons_.reset();
            queued_decks_ = {};
        }
    }

    void on_stop(dream::System&, const char*) override {
        // The guest has stopped. Finish a queued local write before process exit.
        if (pending_.valid())
            complete_write(false);
        if (queued_.any() || queued_lessons_.any() || queued_decks_.any()) {
            start_write();
            if (pending_.valid()) complete_write(false);
        }
        root_.clear();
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
        const auto& rects = artwork_;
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
            const float y = toast_top_ + static_cast<float>(rect.y);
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
        try {
            const auto result = pending_.get();
            earned_ |= result.saved;
            queued_ &= ~earned_;
            if ((result.saved & writing_) != writing_ ||
                (result.lessons & writing_lessons_) != writing_lessons_)
                std::fputs("trophy: could not save all local receipts\n", stderr);
            for (std::size_t i = 0; i < trophies::Count; ++i)
                if (result.created[i])
                    std::printf("trophy: unlocked %s\n", trophies::catalog[i].name);
            if (notify) notifications_ |= result.created;
        } catch (const std::exception&) {
            std::fputs("trophy: receipt write failed\n", stderr);
        }
    }

    void notify_next() {
        std::size_t index = 0;
        while (!notifications_[index]) ++index;
        notifications_.reset(index);
        const auto& settings = dreamcomp::settings();
        const bool popup = settings.get_bool("trophy_popups", true);
        // About Magic and the starter confirmation use the bottom for help text.
        toast_top_ = (index == trophies::ADuelistsFirstDay || index == trophies::ColorScholar ||
                      index == trophies::PickAColor) ? 16.f : 402.f;
        // Leave the bottom command hints and top life totals clear during play.
        if (index == trophies::ManaOnTheTable || index == trophies::TheSpellIsCast ||
            index == trophies::FirstStrikeOfTheJourney) toast_top_ = 337.f;
        artwork_ = popup ? badge(trophies::catalog[index]) : std::vector<Rect>{};
        toast_until_ = Clock::now() + std::chrono::seconds(popup ? 5 : 1);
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

    static std::vector<Rect> badge(const trophies::Definition& trophy) {
        constexpr int width = 272, height = 50;
        const std::uint32_t gold = trophy.tier == trophies::Tier::Silver ? 0xFFE8DCD3u :
                                   trophy.tier == trophies::Tier::Platinum ? 0xFFFFF394u :
                                   trophy.tier == trophies::Tier::Gold ? 0xFF4CDEFFu : 0xFF61BCF1u;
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
                                 (std::string(trophies::tier_name(trophy.tier)) + " TROPHY").c_str(), {gold, 0, 1});
        dream::render::draw_text(image.data(), width, width, height, 48, 24,
                                 trophy.name, {0xFFF5F4FFu, 0,
                                 dream::render::text_width(trophy.name, 2) <= width - 52 ? 2u : 1u});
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
    }

    std::filesystem::path root_;
    trophies::DuelEligibility eligibility_;
    trophies::TutorialObserver tutorials_;
    trophies::StarterObserver starter_;
    MapReader map_;
    trophies::TownObserver town_;
    trophies::EditorObserver editor_;
    trophies::DeckEvents queued_decks_;
    trophies::CampaignProgressObserver campaign_;
    trophies::Awards earned_, notifications_, queued_, writing_;
    trophies::Lessons queued_lessons_, writing_lessons_;
    std::future<trophies::Written> pending_;
    std::vector<Rect> artwork_;
    bool eligible_ = false;
    bool audio_allowed_ = false;
    float toast_top_ = 402.f;
    Clock::time_point toast_until_{};
#ifdef DREAM_WITH_AUDIO
    SDL_AudioStream* stream_ = nullptr;
    Clock::time_point sound_until_{};
#endif
};

}  // namespace mtg
