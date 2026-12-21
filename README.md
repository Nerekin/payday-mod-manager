# Payday 2 Mod Manager (Linux)

A lightweight, native C++20 mod manager for **Payday 2** on Linux. Currently implemented as a modular CLI application with persistent filesystem management, designed to be extended with a Qt6 graphical interface and built-in mod downloading.

## Features

- **Automatic Mod Discovery:** Scans the `mods/` directory on startup and automatically detects both active and disabled mods.
- **Persistent Enable / Disable:** Toggles mod status by safely renaming mod directories (`<mod_name>` ↔ `<mod_name>.disabled`) using `std::filesystem`.
- **Mod Management CLI:** Interactive console menu to list, add, search, and toggle mods with input validation.
- **Modular Architecture:** Business logic encapsulated in a `ModManager` class (`.h` / `.cpp` separation) ready for future GUI integration.

## Tech Stack

- **Language:** C++20 (STL, `std::filesystem`, `std::string_view`)
- **Build System:** CMake (≥ 3.16)
- **Platform:** Linux (developed and tested on Arch Linux)

## Prerequisites

- A C++20-compatible compiler (e.g., `g++` or `clang++`)
- `cmake` (≥ 3.16)
- `make` or `ninja`

On Arch Linux:
```bash
sudo pacman -S --needed base-devel cmake
```

## Build & Run

This project uses out-of-source CMake builds:

```bash
git clone [https://github.com/Nerekin/payday-mod-manager.git](https://github.com/Nerekin/payday-mod-manager.git)
cd payday-mod-manager
cmake -S . -B build
cmake --build build
./build/paydaymodlauncher
```

> **Note:** Run the executable from the project root directory so it uses the `mods/` folder in the repository root.

## Project Structure

```text
.
├── CMakeLists.txt   # CMake build configuration
├── main.cpp         # CLI entry point and interactive menu
├── ModManager.h     # Mod struct and ModManager class declaration
└── ModManager.cpp   # ModManager implementation and filesystem logic
```

## Roadmap

- [x] Interactive CLI menu with input handling
- [x] OOP refactoring (`ModManager` class, header/source separation)
- [x] Filesystem persistence (`.disabled` directory renaming & scanning)
- [x] CMake build system (`-Wall -Wextra`, C++20)
- [ ] Graphical user interface with Qt6 Widgets
- [ ] Mod downloading (`QNetworkAccessManager`) and archive extraction
- [ ] Configuration file support and logging
