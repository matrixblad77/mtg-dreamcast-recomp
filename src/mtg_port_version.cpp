#include "dreamcomp/frontend.h"

namespace {
struct PortVersion {
    PortVersion() { dreamcomp::set_port_version("0.9.10-beta"); }
};

PortVersion version;
}
