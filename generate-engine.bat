@echo off

title Engine Generation

setlocal

echo Saving engine root as env variable: 

setx ECLIPSED_ENGINE_ROOT "%~dp0\"

echo.
echo.

echo ==== Begun: Generating engine reflection ====

"%~dp0Tools\HeaderTool.exe" "%~dp0Source/EclipsedEngine/EclipsedEngine/" "%~dp0Source/Generated/" true
"%~dp0Tools\HeaderTool.exe" "%~dp0Sandbox/Content/" "%~dp0Sandbox/Generated/" true

echo.
echo.
echo.

echo ==== Begun: Generating project ====
echo.

@REM cmake -G "Visual Studio 18 2026" ^
@REM     -T host=x64 ^
@REM     -S . ^
@REM     -B Temp/Binary ^
@REM     -DBUILD_EDITOR=ON ^
@REM     -D USE_SANDBOX=ON

cmake --preset editor


echo.
call Tools/Setup/copy-engine-dlls.bat
call Tools/Setup/copy-etc-files.bat

echo === Begun: Generating slnx file ===
cd Tools/Setup

set CUR_DIR=%~dp0
MoveSLNX.exe %CUR_DIR%/Temp/Binary/ ../.. Eclipsed-Engine
echo === Completed: Completed generating slnx file ===

echo.
echo === Completed: Generating engine project ===

endlocal 

pause