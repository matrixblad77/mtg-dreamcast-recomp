#include "dreamcomp/frontend.h"

#include <cstdio>
#include <cstdlib>

namespace {
struct PortVersion {
    PortVersion() {
        constexpr auto release = "0.9.17-beta";
        dreamcomp::set_port_version(release);
        if (std::getenv("MTG_SUPPORT_REPORT")) {
            std::printf("mtg-support: version %s\n", release);
            std::fflush(stdout);
        }
    }
};

PortVersion version;
}

