@echo off
setlocal EnableExtensions
rem The public wrapper passes a validated film name and a source path.
set "film=%~1"
if not exist ".build" mkdir ".build"
where g++ >nul 2>nul
if not errorlevel 1 (
    g++ -O3 -std=c++17 -pthread -Isrc src\main.cpp "films\%film%\film.cpp" src\ffmpeg.cpp -o ".build\%film%.exe"
    if errorlevel 1 exit /b 1
    exit /b 0
)
where cl >nul 2>nul
if errorlevel 1 (
    if exist "%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" (
        for /f "usebackq tokens=*" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do call "%%i\VC\Auxiliary\Build\vcvars64.bat" >nul
    )
)
where cl >nul 2>nul
if errorlevel 1 (
    echo Install a C++17 compiler. See Setup in README.md.
    exit /b 1
)
cl /nologo /EHsc /std:c++17 /O2 /utf-8 /Isrc /Fo.build\ src\main.cpp "films\%film%\film.cpp" src\ffmpeg.cpp /Fe:".build\%film%.exe"
exit /b %errorlevel%
