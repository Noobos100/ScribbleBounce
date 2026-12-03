# ScribbleBounce

ScribbleBounce is a vertical platform game built with C++23 and SFML 3. The player
bounces upward through an endless beanstalk, collects bonuses, avoids enemies,
and tries to reach the highest score possible.

The project uses C++ modules and CMake FetchContent. SFML is downloaded
automatically during configuration.

## Features

- Procedurally generated platforms
- Moving platforms at higher scores
- Birds and bad bunnies as enemies
- Bonus stages entered through mysterious doors
- Collectible jump boosts, invincibility, anvil effects, and extra retries
- Pause, restart, and continue actions
- Save a score with a player name after game over
- Built-in tutorial and controls menu
- Catch2 unit tests

## Controls

| Key | Action |
| --- | --- |
| Left / Right | Move (defaults) |
| Space (hold) | Use the anvil effect while it is active (default) |
| Up / Down | Navigate menu and game-over options (defaults) |
| Enter | Confirm a menu or game-over selection (default) |
| Escape | Go back (default) |
| Backspace | Delete a character from the game-over name (default) |
| Text input | Enter a name of up to 20 characters after game over |
| P | Pause or resume (default) |

Change keyboard bindings from **Options > Controls**: select an action, press
the current confirm key, then press the key to assign. Duplicate bindings are
rejected. Bindings are saved in `controls.cfg` in the process working
directory; if the file is absent, the defaults above are used. Letters, digits,
Space, Enter, Escape, Backspace, Tab, and the arrow keys can be assigned.

Saved scores are appended to `scores.csv` in the process working directory as
`name,score` rows.

## Requirements

- CMake 4.4 or newer
- C++23-compatible compiler with C++ module support
- Git, for CMake to download SFML and Catch2
- A desktop environment that supports SFML

### Windows

The project is configured for Microsoft Visual C++ (MSVC) and the standard library
module included with the compiler installation.

### Linux

The build configuration requires Clang and the matching LLVM `libc++`
installation, including `std.cppm` and `std.compat.cppm`. For example, on Debian or
Ubuntu:

```sh
sudo apt update
sudo apt install cmake ninja-build clang lld git
sudo apt install libc++-dev libc++abi-dev
```

Package names and available LLVM versions vary by distribution.

## Building

The project fetches SFML 3.1.0 and Catch2 during the CMake configure step.

### Command line

```sh
cmake -S . -B build -G "Ninja" -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Run the game:

- Windows: `build\ScribbleBounce.exe`
- Linux: `build/ScribbleBounce`

For a debug build, replace `Release` with `Debug`.

### CLion

1. Open the repository folder in CLion.
2. Let CMake load the project.
3. Select the `ScribbleBounce` run configuration.
4. Build and run.

## Tests

The unit tests use Catch2 and are built as a separate `tests` executable.

```sh
cmake -S . -B build -G "Ninja" -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build --output-on-failure
```

You can also run the test executable directly:

- Windows: `build\tests.exe`
- Linux: `build/tests`

## Project Structure

```text
src/
  Core/       Game loop, level generation, enemy management, bonus levels
  Entities/   Player, platforms, doors, items, and enemies
  Input/      Input interface and keyboard implementation
  Rendering/  SFML renderer and rendering abstraction
  UI/         Main menu, tutorial, and controls screens
tests/        Catch2 unit tests
cmake/        CMake helpers and compile settings
```
