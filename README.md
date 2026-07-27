# Chitikka (unified)

Single-folder build of the Chitikka face-shape analyzer and hairstyle recommender.

## What's included

| File | Role |
|------|------|
| `selfiewindow.ui` | Selfie upload + hair questionnaire (from `selfiepreview_fixed.ui`) |
| `resultswindow.ui` | Results screen (from `CHITTIKA.ui`) |
| `faceanalyzer.cpp` | 68-point landmark detection + face-shape classifier |
| `face_dataset.csv` | Training measurements used to tune classifier profiles |
| `validate_classifier.py` | Checks classifier metrics against the CSV |
| `models/shape_predictor_68_face_landmarks.dat` | dlib landmark model |
| `dlib/` | dlib library (junction to shared copy) |

## Build (Windows)

Requirements already on this machine:

- Qt 6.11.1 MinGW (`C:\Qt\6.11.1\mingw_64`)
- OpenCV MinGW (`C:\OpenCV-MinGW-Build-OpenCV-4.5.5-x64`)
- CMake + Ninja (bundled with Qt)

```bat
build.bat
```

Run:

```bat
build\Chitikka.exe
```

## Usage

1. Launch `Chitikka.exe`.
2. Upload a front-facing selfie.
3. Select hair situation, type, and density.
4. Click **Continue** to see your face shape and hairstyle suggestions.

## Classifier

Measurements match `DataCollection.cpp` / `face_dataset.csv`:

- Face length: landmarks 27 → 8
- Cheekbone width: 2 → 14
- Jaw width: 4 → 12
- Chin angle: 5 – 8 – 11

The app uses a 5-feature nearest-profile classifier (face ratio, forehead ratio, jaw ratio, chin ratio, chin angle). Oblong faces use a dedicated length/narrow-jaw heuristic because Oblong was not in the training CSV.

Validate dataset alignment:

```bat
python validate_classifier.py
```
