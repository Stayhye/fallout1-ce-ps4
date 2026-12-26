# Fallout 1 CE PS4 build

Build on **Linux x86_64**: the OpenOrbis packaging tools used by
`os/ps4/packaging.cmake` (`PkgTool.Core`, `create-gp4`) are Linux binaries.

Requirements:
- OpenOrbis toolchain, with `OPENORBIS` (or `OO_PS4_TOOLCHAIN`) pointing at it
- OpenOrbis SDL2 and zlib portlibs, and `libjbc.a` in `$OPENORBIS/usr/lib`
- Optional: `ORBIS_COMPAT_DIR` for extra compat headers

Build: `os/ps4/build.sh` (add `clean` to wipe `build-ps4/`).

Game data is not bundled. Put your own copy of Fallout 1 under `/data/fallout1/` on the console.
