#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
#
# SPDX-License-Identifier: BSD-3-Clause

# Packages a built ebgstudio for download: the program (with SDL2's shared library beside it on Linux; on Windows, SDL2
# is linked in), the models it comes with, a short README and the licenses of what it is built from. Run from the top
# of the repository, after a standalone Release build of Studio/ (which puts the binary in Studio/). Used by
# .github/workflows/release.yml.
#
#   Scripts/package-studio.sh linux   <version> <build dir>
#   Scripts/package-studio.sh windows <version> <build dir> <vcpkg's installed/x64-windows-static dir>
#
# Writes ebgstudio-<version>-linux-x86_64.tar.gz or ebgstudio-<version>-windows-x64.zip in the current directory.

set -euo pipefail

if [[ $# -lt 3 ]]; then
  sed -n '6,14p' "$0" | sed 's/^# \{0,1\}//'
  exit 2
fi

platform=$1
version=${2//\//-}
build=$3

case "$platform" in
linux)
  name="ebgstudio-${version}-linux-x86_64"
  ;;
windows)
  name="ebgstudio-${version}-windows-x64"
  vcpkgInstalled=${4:?the vcpkg installed directory SDL2 was linked from is needed on Windows}
  ;;
*)
  echo "package-studio.sh: the platform is linux or windows, not '$platform'" >&2
  exit 2
  ;;
esac

rm -rf "$name"
mkdir -p "$name/licenses"

# The program and SDL2. On Linux, the library the build linked, beside the binary in lib/, which the binary's RUNPATH
# names; on Windows, SDL2 is linked into ebgstudio.exe (vcpkg's static SDL2), so only its license is copied.
if [[ "$platform" == linux ]]; then
  cp Studio/ebgstudio "$name/"
  mkdir -p "$name/lib"

  library=$(ldd Studio/ebgstudio | awk '/libSDL2-2\.0\.so/ {print $3}')

  if [[ -z "$library" ]]; then
    echo "package-studio.sh: ebgstudio does not link SDL2" >&2
    exit 1
  fi

  cp -L "$library" "$name/lib/"
  patchelf --set-rpath '$ORIGIN/lib' "$name/ebgstudio"

  # SDL2's license, from the package the library came with.
  sdlPackage=$(dpkg -S "$(readlink -f "$library")" 2> /dev/null | head -1 | cut -d: -f1 || true)

  if [[ -z "$sdlPackage" ]]; then
    echo "package-studio.sh: $library is not from a Debian package, whose copyright file is SDL2's license" >&2
    exit 1
  fi

  cp "/usr/share/doc/$sdlPackage/copyright" "$name/licenses/SDL2.txt"
else
  cp Studio/ebgstudio.exe "$name/"
  cp "$vcpkgInstalled/share/sdl2/copyright" "$name/licenses/SDL2.txt"
fi

# The models it comes with.
cp -r Studio/Models "$name/Models"

# The licenses: EBGeometry's, and those of what is compiled in (Dear ImGui, the fonts, the file dialogs) or beside.
cp LICENSE "$name/LICENSE.txt"
cp "$build/_deps/ebgstudio_imgui-src/LICENSE.txt" "$name/licenses/DearImGui.txt"

fetch() {
  curl -fsSL --retry 3 -o "$2" "$1"
}

fetch https://raw.githubusercontent.com/rsms/inter/v4.1/LICENSE.txt "$name/licenses/Inter.txt"
fetch https://raw.githubusercontent.com/JetBrains/JetBrainsMono/v2.304/OFL.txt "$name/licenses/JetBrainsMono.txt"
fetch https://raw.githubusercontent.com/samhocevar/portable-file-dialogs/c12ea8c9a727f5320a2b4570aee863bbede2a204/COPYING \
  "$name/licenses/portable-file-dialogs.txt"

cat > "$name/README.txt" << EOF
ebgstudio ${version}

ebgstudio opens a model written in EBGeometry's .ebg language in a window that reloads it whenever its files change;
it also checks, prints and renders models from the command line. This build runs on the CPU. The window needs a
desktop: on Linux, X11 or Wayland, whose libraries SDL2 (in lib/) opens when the window starts. If the window does
not open on Linux, name the one to use: SDL_VIDEODRIVER=x11 ./ebgstudio (or SDL_VIDEODRIVER=wayland). On Windows,
ebgstudio.exe is self-contained: it needs nothing else installed.

  ebgstudio                                   the window, empty (File > New or Open)
  ebgstudio Models/cooling_block/setup.ebg    open a model in the window
  ebgstudio check <model> --all-domains       check a model and that its domains are complete
  ebgstudio --help                            everything else

Models/ holds the models it comes with: starting points to copy. The documentation, and how to build ebgstudio for a
GPU, are at https://ebgeometry.github.io/EBGeometry/.

EBGeometry is BSD-3-Clause licensed (LICENSE.txt). ebgstudio is built with SDL2 (zlib license), Dear ImGui (MIT),
the Inter and JetBrains Mono fonts (SIL Open Font License 1.1) and portable-file-dialogs (WTFPL): see licenses/.
EOF

if [[ "$platform" == linux ]]; then
  tar -czf "$name.tar.gz" "$name"
else
  7z a -tzip "$name.zip" "$name" > /dev/null
fi

rm -rf "$name"

echo "package-studio.sh: wrote $name"
