@echo off
setlocal

set QT=C:\Qt\6.11.1\mingw_64
set MINGW=C:\Qt\Tools\mingw1310_64
set CMAKE=C:\Qt\Tools\CMake_64
set OPENCV=C:\OpenCV-MinGW-Build-OpenCV-4.5.5-x64
set PATH=%MINGW%\bin;%QT%\bin;%CMAKE%\bin;C:\Qt\Tools\Ninja;%PATH%

cd /d "%~dp0"

if not exist build mkdir build
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=%QT% -DOpenCV_DIR=%OPENCV%
if errorlevel 1 exit /b 1

cmake --build build
if errorlevel 1 exit /b 1

echo.
echo Build complete: %~dp0build\Chitikka.exe
echo Run Chitikka.exe from the build folder.
pause
