#!/bin/sh
# Prepare a machine for matching work:
#
#     tools/setup.sh <folder>
#
# <folder> holds the things this public repository must not contain:
#
#     MICRO.ENG          the reference executable, from your own copy of the game
#     msvc-4.10-6038/    Visual C++ 4.1 (BIN, INCLUDE, LIB)
#     dxsdk-6.0/         DirectX SDK headers (include), only needed by the DirectX units
#
# or the last two packed as msvc-4.10-6038.tar.gz and dxsdk-6.0.tar.gz. They are copied or
# unpacked to ~/.mm3 (set MM3_HOME to change that). Installs Wine and Capstone if they are
# missing, which needs root on Debian or Ubuntu.
set -eu

from=${1:?usage: tools/setup.sh <folder with MICRO.ENG and msvc-4.10-6038>}
home=${MM3_HOME:-$HOME/.mm3}
mkdir -p "$home"

cp "$from/MICRO.ENG" "$home/MICRO.ENG"
echo "b39761fbc5233431f106de219f843233657dbe82  $home/MICRO.ENG" | sha1sum -c -

for tree in msvc-4.10-6038 dxsdk-6.0; do
    if [ -d "$home/$tree" ]; then
        :
    elif [ -f "$from/$tree.tar.gz" ]; then
        tar -xzf "$from/$tree.tar.gz" -C "$home"
    elif [ -d "$from/$tree" ]; then
        cp -r "$from/$tree" "$home/$tree"
    elif [ "$tree" = dxsdk-6.0 ]; then
        echo "note: no $tree, so units that include DirectX headers will not compile"
    else
        echo "error: $tree not found in $from" >&2
        exit 1
    fi
done

if ! command -v wine >/dev/null; then
    dpkg --add-architecture i386
    apt-get update
    # The compiler is a 32-bit program, so the 32-bit Wine is the one that matters.
    apt-get install -y --no-install-recommends wine wine32:i386
fi
python3 -c 'import capstone' 2>/dev/null ||
    python3 -m pip install capstone ||
    python3 -m pip install --break-system-packages capstone

# Create the Wine prefix once, so that parallel compiles do not race to do it. Wine crashes when
# the environment is large.
env -i HOME="$HOME" PATH=/usr/local/bin:/usr/bin:/bin WINEPREFIX="${WINEPREFIX:-$home/wine}" \
    WINEDEBUG=-all WINEDLLOVERRIDES=mscoree,mshtml= wineboot -i

cd "$(dirname "$0")/.."
python3 tools/decomp.py gate
