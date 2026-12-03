@echo off

setlocal

call common.bat :GetEnginePath
call common.bat :GetPluginName
call common.bat :GetApiKey
call common.bat :GetEngineOutputPath


if "%~1"=="" (
    set "LIBRARY_TYPE=SHARED"
) else (
    set "LIBRARY_TYPE=%~1"
)

cd ..

mkdir Temp
mkdir Temp/Library

cmake -G "Visual Studio 18 2026"    ^
    -T host=x64                     ^
    -S .                            ^
    -B Temp/Library/DLL-Plugin-Binary   ^
    -DENGINE_PATH="%ENGINE_PATH%"   ^
    -DPLUGIN_NAME="%PLUGIN_NAME%"   ^
    -DPLUGIN_LIBRARY_TYPE="%LIBRARY_TYPE%"  ^
    -DENGINE_OUTPUT_PATH="%ENGINE_OUTPUT_PATH%"  ^
    -DPLUGIN_API_KEY="%API_KEY%"

set "RESULT=%ERRORLEVEL%"

pause

endlocal & exit /b %RESULT%