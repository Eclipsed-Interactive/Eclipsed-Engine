"%~dp0Tools\HeaderTool.exe" "%~dp0Source/EclipsedEngine/EclipsedEngine/" "%~dp0Source/Generated/" true
"%~dp0Tools\HeaderTool.exe" "%~dp0Sandbox/Content/" "%~dp0Sandbox/Generated/" true

cmake -G "Visual Studio 18 2026" -T host=x64 -S . -B Temp/GameBinary -D BUILD_EDITOR=OFF -D GAME_PROJECT_DIR="%~dp0Sandbox"

pause