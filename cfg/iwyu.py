#!/ usr / bin / env python3
"""include-what-you-use launcher that ignores suggestions mutiny can't follow.

Run in place of include-what-you-use (see the iwyu preset). Arguments are
passed through. Exits non-zero if any suggestion remains after filtering.
CMake only propagates a non-zero exit when "-Xiwyu --error" is in the command
line, so the preset passes it even though this script decides the exit status.

The remaining suggestions are printed in include-what-you-use's own format, so
they can be applied with iwyu-fix-includes.

Ignored:
  * Adding <cstdint>-style headers and removing <stdint.h>-style headers: the
    library must build without the C++ standard library, which has no <c...>
    wrappers, so C headers are used throughout.
  * Adding <string>, <exception> and <stdexcept>: their uses are guarded by
    MUTINY_USE_STD_CPP_LIB or MUTINY_HAVE_EXCEPTIONS, which IWYU can't see
    from the include list.
  * Forward declarations: they are redundant with the includes above and
    IWYU suggests them for classes that the test macros generate.
  * Removing includes from public headers: what a public header includes is
    part of its interface.
"""

import re
import subprocess
import sys

IGNORED_ADDS = re.compile(r"#include <(c[a-z]+|string|exception|stdexcept)>")
IGNORED_REMOVES = re.compile(r"- #include <[a-z_]+\.h>")
FORWARD_DECLARATION = re.compile(r"(- )?(namespace .*\{ )?(class|struct|enum) [^;]*;")
PUBLIC_HEADER = re.compile(r"(^|/)include/mu/")

HEADING = re.compile(r"^(\S+) should (add|remove) these lines:$")
FULL_LIST = re.compile(r"^The full include-list for (\S+):$")


def parse(stderr):
    """Return {file: {"add": [...], "remove": [...], "full": [...]}}."""
    files = {}
    section = None
    in_full_list = False
    for line in stderr.splitlines():
        if m := HEADING.match(line):
            entry = files.setdefault(m[1], {"add": [], "remove": [], "full": []})
            section, in_full_list = entry[m[2]], False
        elif m := FULL_LIST.match(line):
            entry = files.setdefault(m[1], {"add": [], "remove": [], "full": []})
            section, in_full_list = entry["full"], True
        elif line == "---":
            section = None
        elif section is not None and line.strip():
            section.append(line)
        elif section is not None and not in_full_list:
            section = None
    return files


def keep(file, what, line):
    if FORWARD_DECLARATION.match(line):
        return False
    if what == "add":
        return not IGNORED_ADDS.match(line)
    return not (IGNORED_REMOVES.match(line) or PUBLIC_HEADER.search(file))


def main():
    proc = subprocess.run(
        ["include-what-you-use", *sys.argv[1:]],
        stderr=subprocess.PIPE,
        text=True,
    )
    report = []
    for file, lists in parse(proc.stderr).items():
        add = [l for l in lists["add"] if keep(file, "add", l)]
        remove = [l for l in lists["remove"] if keep(file, "remove", l)]
        if not (add or remove):
            continue
        out = [f"{file} should add these lines:", *add, ""]
        out += [f"{file} should remove these lines:", *remove, ""]
        out += [f"The full include-list for {file}:", *lists["full"], "---"]
        report.append("\n".join(out))
    if report:
        print("\n".join(report), file=sys.stderr)
        return 1
#Pass through real compiler errors.
    if proc.returncode not in (0, 1) or "error:" in proc.stderr:
        print(proc.stderr, file=sys.stderr)
        return proc.returncode or 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
