"""Verify the selected disc against the port's documented English boot hash."""

import hashlib
from pathlib import Path
import sys


def read_verified_boot(framework, disc, config):
    sys.path.insert(0, str(Path(framework) / "engine/tools/dcdisc"))
    from dcdisc import open_image
    from dcdisc.ipbin import parse_ipbin, read_ipbin
    from dcdisc.iso9660 import Iso9660
    from dcdisc.scramble import descramble

    expected = next(
        line.partition("=")[2].split("#", 1)[0].strip().strip('"')
        for line in Path(config).read_text(encoding="utf-8").splitlines()
        if line.strip().startswith("sha1_1st_read")
    )
    with open_image(disc) as image:
        info = parse_ipbin(read_ipbin(image))
        boot = Iso9660(image).read_path(info.boot_filename)
    if hashlib.sha1(boot).hexdigest() != expected:
        boot = descramble(boot)
        if hashlib.sha1(boot).hexdigest() != expected:
            raise ValueError("This disc does not match the verified English v1.2 Alpha input.")
    return boot


def main(framework, disc, config):
    read_verified_boot(framework, disc, config)
    print("English v1.2 boot executable verified.")


if __name__ == "__main__":
    try:
        main(*sys.argv[1:])
    except (OSError, ValueError, StopIteration) as error:
        sys.exit(str(error))
