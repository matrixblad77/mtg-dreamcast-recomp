#include "dreamcomp/frontend.h"

namespace {
struct PortVersion {
    PortVersion() { dreamcomp::set_port_version("0.9.9-beta"); }
};

PortVersion version;
}
