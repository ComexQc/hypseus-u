# Hypseus U (Wii U port)

Work-in-progress port of Hypseus Singe to the Wii U (Aroma), based on
Hypseus Singe v2.12.1 (the last SDL2 release; the Wii U only has SDL2).

## Build

With devkitPro (`wiiu-dev`, `wiiu-sdl2`, `wiiu-sdl2_mixer`, `wiiu-sdl2_image`,
`wiiu-sdl2_ttf`, `ppc-libvorbis`, `ppc-zlib`, `ppc-libzip`):

    /opt/devkitpro/portlibs/wiiu/bin/powerpc-eabi-cmake -S src -B build-wiiu
    cmake --build build-wiiu

or with Docker:

    docker run --rm -v $PWD:/src -w /src devkitpro/devkitppc:latest \
      sh -c '/opt/devkitpro/portlibs/wiiu/bin/powerpc-eabi-cmake -S src -B build-wiiu && cmake --build build-wiiu'

The result is `build-wiiu/hypseus.wuhb`. Every push to the `wiiu` branch also
builds it on GitHub Actions (download it from the run's artifacts).

## Wii U specific changes

- libmpeg2 is built with CMake (`src/3rdparty/libmpeg2/wiiu/config.h`), no autotools.
- `UNIX` + `WIIU` defined for the `CafeOS` target in `config.h`.
- Big-endian fixes for the Z80 (`m80_internal.h`) and 6502 (`nes6502.cpp`) word reads.
- luasocket and the RS232 Lua module are left out (no serial port / Unix sockets).
- No `dlopen`; small POSIX shims in `src/wiiu/wiiu_compat.c`.

## Status

- [x] Compiles to a `.wuhb`
- [ ] Launch a Singe game from the SD card (arguments, paths, launcher)
- [ ] GamePad / Wiimote controls, gun games

## Covers and bezels

- Covers: put `SD:/hypseus/covers/<name>.png` (or `.jpg`). `<name>` is the
  .bat name, the name shown in the list, or the game folder (e.g. `maddog`).
  Without a cover the launcher shows the game's bezel.
- Bezels: a 4:3 game whose .bat has no `-bezel` uses
  `SD:/hypseus/bezels/wiiu_<game folder>.png` when it exists.
- Gun games with `-manymouse`: each Wii Remote is its own gun (remote 2 =
  player 2, its + / - are Start 2 / Coin 2).
