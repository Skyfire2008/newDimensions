# game

C++20, SDL3 (window, input, OpenGL context), OpenGL 4.5 core through glad, GLM, Jolt Physics.

## What you need

- CMake 3.25 or newer, Ninja, Clang with lld (or GCC, see below)
- clangd (the VSCodium extension offers to download it if it's missing)
- SDL3: an installed SDL3 development package is used if there is one. Otherwise SDL is
  built from source, which needs the X11/Wayland development packages listed in SDL's
  [docs/README-linux.md](https://github.com/libsdl-org/SDL/blob/main/docs/README-linux.md#build-dependencies).
  If one is missing, CMake stops and names it.

GLM and Jolt are downloaded and built automatically on the first build.

## VSCodium

Open the folder and install the recommended extensions when asked (clangd, CodeLLDB,
Doxygen Documentation Generator). Use the native VSCodium package rather than the Flatpak:
the Flatpak runs builds inside its sandbox, where your compilers aren't visible.

| Action | How |
| --- | --- |
| Build Debug | Ctrl+Shift+B |
| Build Release | Terminal > Run Task > Build (release) |
| Debug | F5, with "Debug build" or "Release build" picked in Run and Debug |
| Format | On save, using .clang-format |
| Doc comment | Type `/**` above a function and press Enter |

The first build takes a few minutes (SDL3 and Jolt). Error squiggles and completion from
clangd start working after it, once build/debug/compile_commands.json exists.

## Terminal

```sh
cmake --preset debug && cmake --build --preset debug      # build/debug/game
cmake --preset release && cmake --build --preset release  # build/release/game
```

`debug-gcc` and `release-gcc` do the same with GCC. To make GCC the default for the
editor tasks, change the compilers in the `base` preset in CMakePresets.json and delete
the build folder.

## Configurations

- Debug: `-O0 -g`, OpenGL debug output, Jolt asserts on.
- Release: `-O3 -DNDEBUG` with link-time optimization, so calls between .cpp files can be
  inlined.

## Adding code

Put `.h` and `.cpp` files anywhere under `src/`; the build picks them up by itself.
To update a dependency, change its URL in CMakeLists.txt, and replace URL_HASH with the
new file's `sha256sum`.
