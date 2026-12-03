@echo off

setlocal

pushd "%~dp0External\Engine"
call generate-engine.bat
popd

cmake --build "%~dp0External\Engine\Temp\Binary" --config Debug

endlocal