# Building Mapnik on Windows with MSYS2 UCRT64

This branch builds Mapnik with gcc from MSYS2's UCRT64 environment. The result is a
`libmapnik.dll`, its input plugins under `bin/mapnik/input`, and a `libmapnik.pc` that
gcc-based consumers (cgo, for example) can use through pkg-config. Upstream CI covers
MSVC with vcpkg; this is the gcc route, which the upstream docs do not describe.

## 1. Install the toolchain and libraries

Update MSYS2 fully first. A partial upgrade can leave GCC 16 with an old binutils,
and the build then crashes the first time a map with a layer is loaded (a wrong
thread-local storage offset in `proj_transform_cache::init`). Run this in an MSYS2
shell, twice if the first run updates the runtime and asks you to restart:

```bash
pacman -Syuu
```

Then install the build tools and libraries:

```bash
pacman -S --needed \
  mingw-w64-ucrt-x86_64-{gcc,cmake,ninja,pkgconf} \
  mingw-w64-ucrt-x86_64-{boost,icu,freetype,harfbuzz,libxml2} \
  mingw-w64-ucrt-x86_64-{libpng,libjpeg-turbo,libtiff,proj,sqlite3,gdal}
```

## 2. Configure, build and install

From an UCRT64 shell:

```bash
bash utils/win-checks/configure-ucrt64.sh
```

The script writes the build tree to `../mapnik-build-ucrt64` and installs into
`../mapnik-install-ucrt64`, beside the source checkout. Cairo, WebP, AVIF, the
`pgraster` plugin and the `tiles` plugin are switched off. The comments in the script
explain the two linker flags gcc needs on Windows.

## 3. Check the build

`utils/win-checks` has two small programs. Each one exits 0 only when its check passes:

- `plugin_path` loads the input plugins from a directory given on the command line.
  Point it at a path with a non-ASCII character to check Unicode plugin loading.
- `marker_and_text` draws a PNG marker and a text label. On Windows it only passes
  when `mapnik::setup()` has been called (set `WIN_CHECK_SETUP=1`), because the
  automatic setup that registers the image readers is compiled out on Windows.

Build them against the install with CMake and pkg-config
(`PKG_CONFIG_PATH=../mapnik-install-ucrt64/lib/pkgconfig`).

## Running programs that use the build

- Put `mapnik-install-ucrt64/bin` and `C:\msys64\ucrt64\bin` on `PATH`, or copy the
  DLLs next to the program.
- Set `PROJ_DATA` to a folder that holds `proj.db`, for example
  `C:\msys64\ucrt64\share\proj`.
- Call `mapnik::setup()` once at startup before reading any image.
