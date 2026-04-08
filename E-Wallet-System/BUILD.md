# How to build and run the E-Wallet

The app uses **SFML** for the GUI. Install SFML first, then build with the provided Makefile (or your own project).

---

## Requirements

- C++17 compiler (GCC, Clang, or MinGW on Windows)
- [SFML 2.5+](https://www.sfml-dev.org/) (graphics component)

---

## Linux

1. Install SFML and build tools:
   ```bash
   # Debian/Ubuntu
   sudo apt install libsfml-dev build-essential
   ```
2. Build and run:
   ```bash
   make
   ./WalletGUI
   ```

---

## Windows (MinGW)

1. Install [MinGW-w64](https://www.mingw-w64.org/) or use MSYS2: `pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-sfml`
2. Get SFML (e.g. from [SFML downloads](https://www.sfml-dev.org/download.php)) and unzip to a folder, e.g. `C:\SFML`.
3. Build (from the project folder in a MinGW shell):
   ```bash
   make SFML_DIR=C:/SFML
   ```
   Or set `SFML_DIR` in the environment, then run `make`.
4. Run `WalletGUI.exe` from the folder that contains `arial.ttf` (or ensure Arial is on the system path). Copy `arial.ttf` from `C:\Windows\Fonts` if needed.

---

## Visual Studio (without CMake)

1. Create a new **Empty Project** (Windows Desktop Application or Console App, then remove precompiled header if you prefer).
2. Add all source files: `WalletGUI.cpp`, `WalletSystem.cpp`, `User.cpp`, `Transaction.cpp`.
3. Add the project folder to **Include Directories** so that `#include "WalletSystem.h"` etc. resolve.
4. Install SFML (e.g. via [vcpkg](https://github.com/microsoft/vcpkg): `vcpkg install sfml:x64-windows`) and link your project to SFML (include path and link `sfml-graphics.lib`, `sfml-window.lib`, `sfml-system.lib`).
5. Set the project to use **C++17** (Project → Properties → C/C++ → Language → C++ Language Standard).
6. Set **Working Directory** to the project folder (Debugging → Working Directory) so the app finds `wallet_data.dat` and `arial.ttf`.

---

## Run

- Run the executable from the directory that contains (or will contain) `wallet_data.dat`.
- The GUI uses **Arial**. On Windows it looks for `arial.ttf` in the current directory, then `C:\Windows\Fonts\arial.ttf`. Copy `arial.ttf` next to the executable if needed.

If the app exits immediately, check that the font path is correct and the working directory is the project folder.
