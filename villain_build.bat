@echo off
if not exist build mkdir build
pushd build
cl -Zi ..\src\platform_winapi.c user32.lib gdi32.lib
popd