@echo off
setlocal EnableExtensions DisableDelayedExpansion
cd /d "%~dp0"
if "%~1"=="--films" (
    for /d %%i in (films\*) do if exist "%%i\film.cpp" echo %%~nxi
    exit /b 0
)
set "film=the_reply"
set "first=%~1"
if "%first%"=="" goto defaultFilm
if "%first:~0,1%"=="-" goto defaultFilm
set "film=%~1"
echo(%film%| %SystemRoot%\System32\findstr.exe /r /x "[a-zA-Z0-9_-][a-zA-Z0-9_-]*" >nul || exit /b 1
if not exist "films\%film%\film.cpp" (
    echo Unknown film. Try cinebox.cmd --films
    exit /b 2
)
call src\windows-build.cmd "%film%"
if errorlevel 1 exit /b 1
".build\%film%.exe" %2 %3 %4 %5 %6 %7 %8 %9
exit /b %errorlevel%
:defaultFilm
call src\windows-build.cmd "%film%"
if errorlevel 1 exit /b 1
".build\%film%.exe" %*
exit /b %errorlevel%
