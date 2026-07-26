# Chitikka - merged project

This folder merges everything from the separate repos/files into one buildable
Qt app:

| Original file                              | Now lives as              | Role |
|---------------------------------------------|----------------------------|------|
| `selfiepreview.ui` (arnavnakarmi2007-crypto) | `selfiewindow.ui`          | Input screen: upload selfie + answer hair questions |
| `CHITTIKA.ui` (Gryph12)                      | `resultswindow.ui`         | Output screen: shows the classified face shape + recommendations |
| `chitika code 68 points calc.cpp` (THULDA1)  | `faceanalyzer.h/.cpp`      | Landmark detection + ratio-based classifier, refactored into a reusable class |
| `face_dataset.csv`                           | (used to derive the reference ratios already baked into `faceanalyzer.cpp`) |
| *(new)*                                      | `selfiewindow.h/.cpp`      | Wires up the input screen: photo picker, clickable hair-attribute cards, runs the analyzer, opens the results screen |
| *(new)*                                      | `resultswindow.h/.cpp`     | Fills in the results screen with real data instead of the hardcoded "OVAL" |
| *(new)*                                      | `main.cpp`, `CMakeLists.txt` | App entry point + build configuration |

**Only the `<class>` name at the top of each `.ui` file was changed** (both
originally said `MainWindow`, which would clash when compiled together). Every
widget, layout, and style is untouched.

---

## 1. Install the toolchain (one-time setup)

You're starting from scratch on Windows, so install these in order:

### a) A C++ compiler
Install **Visual Studio Community** (free): https://visualstudio.microsoft.com/
During install, check the **"Desktop development with C++"** workload.

### b) Qt (with Qt Creator)
Download the Qt Online Installer: https://www.qt.io/download-qt-installer
When it asks what to install, pick a recent **Qt 6.x** version with the
**MSVC 64-bit** kit, plus **Qt Creator** (usually included by default).

### c) CMake
Qt Creator and Visual Studio both bundle a CMake, so you likely don't need a
separate install. If `cmake --version` doesn't work in a terminal, grab it
from https://cmake.org/download/.

### d) vcpkg (to install OpenCV + dlib)
vcpkg is the easiest way to get OpenCV and dlib on Windows without manual
compiling. In a terminal (PowerShell or "Developer Command Prompt for VS"):

```powershell
git clone https://github.com/microsoft/vcpkg
cd vcpkg
.\bootstrap-vcpkg.bat
.\vcpkg install opencv:x64-windows dlib:x64-windows
```

This **builds OpenCV and dlib from source** - expect it to take anywhere from
20 minutes to over an hour depending on your machine. Let it finish.

### e) The landmark model file
Download `shape_predictor_68_face_landmarks.dat.bz2` from:
http://dlib.net/files/shape_predictor_68_face_landmarks.dat.bz2

Extract it (7-Zip can open `.bz2` files) and place the resulting
`shape_predictor_68_face_landmarks.dat` into this project's `models/` folder,
so you have:

```
Chitikka/models/shape_predictor_68_face_landmarks.dat
```

---

## 2. Open and configure the project

1. Open **Qt Creator**.
2. **File > Open File or Project...** and select `CMakeLists.txt` in this folder.
3. When prompted to configure, pick your Qt 6 MSVC 64-bit kit.
4. You need to point CMake at vcpkg so it can find OpenCV/dlib. In Qt Creator:
   - Go to **Projects** (left sidebar) > your kit > **Build** settings.
   - Under **CMake**, add this variable:
     - Name: `CMAKE_TOOLCHAIN_FILE`
     - Value: the full path to `vcpkg/scripts/buildsystems/vcpkg.cmake`
       (e.g. `C:/dev/vcpkg/scripts/buildsystems/vcpkg.cmake`)
5. Re-run CMake configure (Qt Creator usually does this automatically after
   you change a CMake variable).

If you'd rather use plain CMake from a terminal instead of Qt Creator:

```powershell
cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=C:/dev/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build build
```

## 3. Build and run

Build (Ctrl+B in Qt Creator, or `cmake --build build`), then run. You should
see the selfie/hair-questionnaire screen first. Choose a photo, pick your hair
type/density/situation, click **Continue →**, and it should open the results
screen with a real classified face shape and hairstyle suggestions.

---

## Known gaps / things worth revisiting

- **Hairline** has no matching question on the input screen, so it's always
  hardcoded to "NORMAL" on the results screen (`resultswindow.cpp`). Add a
  hairline question to `selfiewindow.ui` (same clickable-card pattern as the
  others) if you want this to be real.
- **Hairstyle recommendations** (`faceAnalyzer::recommendHairstyles`) are
  placeholders for every shape except Oval, which came from what was already
  in `CHITTIKA.ui`. Replace the lists in `faceanalyzer.cpp` with your own
  curated picks - and consider varying them by hair type/density too, since
  right now they only depend on face shape.
- **`chinLength` measurement**: double-check that the reference ratios in
  `faceanalyzer.cpp` (copied from the classifier's hardcoded profiles) were
  actually computed using the *same* landmark points (`8 → 57`) as this code
  uses. If the profiles were derived from `face_dataset.csv` using a
  different chin measurement (the original `hello.cpp` data-collection
  script measured `8→11` and `8→5` separately), the reference numbers won't
  quite match what this classifier measures, which can bias predictions
  toward the wrong shape.
- **"SAVE RESULTS"** button is currently unconnected - the app doesn't crash if
  you click it, it just does nothing yet.
