#pragma once
#include <array>
#include <deque>
#include <SDL3/SDL.h>

namespace mtg_name {
// Accessed only on the emulation thread (Window::poll and the port vblank).
inline bool active = false, capture = false;
inline std::array<bool, SDL_SCANCODE_COUNT> blocked{};
inline std::deque<char> pending;
inline unsigned delay = 0, hover = 0;
inline void reset() {
    pending.clear();
    delay = hover = 0;
}
inline void begin(bool enabled) {
    capture = active && enabled;
    if (!capture) reset();
}
inline bool consume(const SDL_Event& e) {
    if (e.type == SDL_EVENT_WINDOW_FOCUS_LOST) {
        capture = false;
        reset();
    }
    if (e.type != SDL_EVENT_KEY_DOWN && e.type != SDL_EVENT_KEY_UP) return false;
    const unsigned scan = e.key.scancode;
    if (scan >= blocked.size()) return false;
    if (e.type == SDL_EVENT_KEY_UP) {
        const bool held = blocked[scan];
        blocked[scan] = false;
        return held;
    }
    if (!capture) return blocked[scan];
    if (e.key.key == SDLK_ESCAPE || (e.key.mod & (SDL_KMOD_ALT|SDL_KMOD_CTRL|SDL_KMOD_GUI))) return false;
    blocked[scan] = true;
    if (pending.size() >= 16 || (e.key.repeat && e.key.key != SDLK_BACKSPACE)) return true;
    const auto key = e.key.key;
    if (key == SDLK_BACKSPACE) pending.push_back('\b');
    else if (key == SDLK_RETURN || key == SDLK_KP_ENTER) pending.push_back('\r');
    else if (key >= 'a' && key <= 'z') {
        const bool upper = bool(e.key.mod & SDL_KMOD_SHIFT) != bool(e.key.mod & SDL_KMOD_CAPS);
        pending.push_back(static_cast<char>(upper ? key-32 : key));
    } else {
        auto symbol = SDL_GetKeyFromScancode(e.key.scancode,e.key.mod,false);
        if ((symbol >= '0' && symbol <= '9') || symbol=='!' || symbol=='?' ||
            symbol=='-' || symbol=='_' || symbol=='@' || symbol=='(' || symbol==')')
            pending.push_back(static_cast<char>(symbol));
    }
    return true;
}
inline bool masked(unsigned i, bool down) {
    if (i>=blocked.size()) return true;
    if (!down) blocked[i]=false;
    else if (capture) blocked[i]=true;
    return capture || blocked[i];
}
}
namespace mtg_card_input {
inline bool picker=false, entered=false;
}
