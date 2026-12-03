@echo off

setlocal

cmake -G "Visual Studio 18 2026"    ^
    -T host=x64                     ^
    -S .                            ^
    -B Temp/Library/DLL-Plugin-Binary

endlocal

pause