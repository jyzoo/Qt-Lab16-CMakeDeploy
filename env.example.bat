@echo off
rem Скопируйте этот файл в env.bat (он исключён из Git) и подставьте каталоги своей установки Qt.
set "QT_ROOT=C:\Qt\6.x.x"
set "MINGW_ROOT=C:\Qt\Tools\mingwXXXX_64"
set "CMAKE_ROOT=C:\Qt\Tools\CMake_64\bin"
set "NINJA_ROOT=C:\Qt\Tools\Ninja"
set "PATH=%QT_ROOT%\mingw_64\bin;%MINGW_ROOT%\bin;%CMAKE_ROOT%;%NINJA_ROOT%;%PATH%"
cd /d "%~dp0"
