// Magic: The Gathering: game registration for dreamcomp.
// Durable project-authored hooks and fixes belong in this repository; translated
// SH-4 output is generated during the build and must not be edited by hand.
#include "dreamcomp/hook.h"
#include "dreamcomp/port.h"

namespace {

const dreamcomp::PortInfo kInfo = [] {
    dreamcomp::PortInfo p;
    p.id = "mtg";
    p.title = "Magic: The Gathering";
    return p;
}();

dreamcomp::RegisterPort g_register(kInfo);

}  // namespace

DC_HOOK_ENTRY(starter_deck_label) {
    // QUEST calls the shared BOOT text routine with a formatted label on its
    // stack. Other screens and other modules reuse these addresses.
    if ((c.pr & 0x1fffffffu) != 0x0c286c74u) return false;
    const auto label = m.read32(c.r[15]);
    if (label != c.r[15] + 16 || m.read8(label) != '%' || m.read8(label + 1) != 'C' ||
        m.read8(label + 2) != 0x82 || m.read8(label + 4) != 0) return false;

    // The patched game uses the Shift-JIS fullwidth W, U, B, R and G here.
    // Expand those codes in QUEST's 32-byte display buffer. Keep the %C
    // layout command and leave the separately stored deck name alone.
    const char* color;
    switch (m.read8(label + 3)) {
        case 0x76: color = "White"; break;
        case 0x74: color = "Blue"; break;
        case 0x61: color = "Black"; break;
        case 0x71: color = "Red"; break;
        case 0x66: color = "Green"; break;
        default: return false;
    }
    for (std::size_t i = 0; i <= std::strlen(color); ++i) {
        m.write8(label + 2 + static_cast<std::uint32_t>(i), color[i]);
    }
    return false;
}
