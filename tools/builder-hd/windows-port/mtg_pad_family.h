#pragma once
#include "dream/runtime/input_prompt.h"
#include <SDL3/SDL_gamepad.h>

namespace mtg {
// Keep the boot object's input ABI intact. It tracks the active input method,
// while the window owns controller handles and publishes only the primary type.
enum class PadFamily { Native, Xbox, PS4, PS5, Switch };
inline PadFamily primary_family = PadFamily::Native;

inline PadFamily family_for(SDL_GamepadType type) {
    switch (type) {
    case SDL_GAMEPAD_TYPE_XBOX360:
    case SDL_GAMEPAD_TYPE_XBOXONE: return PadFamily::Xbox;
    case SDL_GAMEPAD_TYPE_PS4: return PadFamily::PS4;
    case SDL_GAMEPAD_TYPE_PS5: return PadFamily::PS5;
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO: return PadFamily::Switch;
    default: return PadFamily::Native;
    }
}
inline PadFamily prompt_family(dream::prompt::Device device) {
    using dream::prompt::Device;
    if (device == Device::Xbox) return PadFamily::Xbox;
    return device == Device::OtherController ? primary_family : PadFamily::Native;
}
}
