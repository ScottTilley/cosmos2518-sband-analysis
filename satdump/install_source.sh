#!/usr/bin/env bash
# Install the experimental module into a separate, already configured source checkout.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
if [[ $# -ne 1 ]]; then echo 'Usage: bash install_source.sh /path/to/SatDump' >&2; exit 2; fi
root=$(cd "$1" && pwd)
expected=63d3cd96c44134e2d4a47220fb5f53d60bbdb6ce
actual=$(git -C "$root" rev-parse HEAD)
[[ "$actual" == "$expected" ]] || { echo "Wrong SatDump revision: $actual; expected $expected" >&2; exit 1; }
[[ -f "$root/src-core/core/module.h" && -f "$root/plugins/CMakeLists.txt" && -d "$root/pipelines" ]] || { echo 'Expected SatDump source files missing' >&2; exit 1; }
for path in plugins/cosmos2518_support pipelines/cosmos2518_live.json pipelines/cosmos2518_test.json; do
    [[ ! -e "$root/$path" ]] || { echo "Already exists: $root/$path; refusing to overwrite" >&2; exit 1; }
done
cp -r "$here/cosmos2518_support" "$root/plugins/"
if ! grep -Fq 'add_subdirectory(cosmos2518_support)' "$root/plugins/CMakeLists.txt"; then
    printf '\nadd_subdirectory(cosmos2518_support)\n' >> "$root/plugins/CMakeLists.txt"
fi
cp "$here/cosmos2518_live.json" "$here/cosmos2518_test.json" "$root/pipelines/"
echo "Installed source and pipelines in $root. Configure and build using the README."
