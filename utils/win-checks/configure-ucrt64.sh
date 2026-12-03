#!/usr/bin/env bash
# Configure, build and install Mapnik with MSYS2 UCRT64 gcc. Run from an UCRT64 shell
# after the libraries are installed (docs/windows-ucrt64.md). Output goes next to the
# source tree: ../mapnik-build-ucrt64 and ../mapnik-install-ucrt64.
set -euo pipefail
export MSYSTEM=UCRT64
export PATH="/ucrt64/bin:${PATH}"
export PKG_CONFIG_PATH="/ucrt64/lib/pkgconfig"
src="$(cd "$(dirname "$0")/../.." && pwd)"
root="$(cd "${src}/.." && pwd)"
build="${root}/mapnik-build-ucrt64"
prefix="${root}/mapnik-install-ucrt64"
# Keep Find modules on UCRT64. A bare search also hits MSYS /usr (zlib, sqlite)
# and a TIFF install under Program Files.
cmake -S "${src}" -B "${build}" -G Ninja \
    -DCMAKE_BUILD_TYPE=Release \
    `# GCC 16 adds old-mangling aliases for lambdas in requires-clauses; on PE they` \
    `# become weak symbols that collide (libmapnik.dll: multiple definition).` \
    -DCMAKE_CXX_FLAGS=-fabi-compat-version=0 \
    `# Template instantiations are exported only by MSVC's class-level dllexport;` \
    `# MinGW needs every symbol exported or plugins hit undefined references.` \
    -DCMAKE_SHARED_LINKER_FLAGS=-Wl,--export-all-symbols \
    -DCMAKE_INSTALL_PREFIX="${prefix}" \
    -DCMAKE_PREFIX_PATH=/ucrt64 \
    -DCMAKE_IGNORE_PREFIX_PATH="C:/msys64/usr;C:/Program Files (x86)/tiff" \
    -DCMAKE_FIND_USE_PACKAGE_REGISTRY=OFF \
    -DCMAKE_FIND_USE_SYSTEM_PACKAGE_REGISTRY=OFF \
    -DCMAKE_FIND_USE_CMAKE_SYSTEM_PATH=OFF \
    -DUSE_CAIRO=OFF \
    -DUSE_WEBP=OFF \
    -DUSE_AVIF=OFF \
    -DUSE_PLUGIN_INPUT_POSTGIS_PGRASTER=OFF \
    -DUSE_PLUGIN_INPUT_TILES=OFF \
    -DUSE_PLUGIN_INPUT_TILES_SSL=OFF \
    -DBUILD_TESTING=OFF \
    -DBUILD_DEMO_VIEWER=OFF
cmake --build "${build}"
cmake --install "${build}"
echo "installed ${prefix}"
