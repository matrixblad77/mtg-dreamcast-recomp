#pragma once
#include <SDL3/SDL_events.h>

namespace mtg {
// Updated at startup and on Apply. Desktop overlays handle events before gameplay.
inline bool allow_mixed_input = true;

inline bool controller_only(bool connected) {
    return connected && !allow_mixed_input;
}

inline bool suppress_desktop(Uint32 type, bool connected) {
    return controller_only(connected) &&
           (type == SDL_EVENT_KEY_DOWN || type == SDL_EVENT_KEY_UP ||
            type == SDL_EVENT_MOUSE_MOTION || type == SDL_EVENT_MOUSE_WHEEL ||
            type == SDL_EVENT_MOUSE_BUTTON_DOWN || type == SDL_EVENT_MOUSE_BUTTON_UP);
}
}
