@echo off

setlocal

cd ..

cmake --build Temp/Library/DLL-Plugin-Binary -- /nodeReuse:false /clp:ForceNoAlign

set "RESULT=%ERRORLEVEL%"

pause

endlocal & exit /b %RESULT%
