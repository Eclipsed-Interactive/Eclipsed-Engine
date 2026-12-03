@echo off

if /i "%~1"==":Setup" goto Setup

exit /b 1


:Setup

    setlocal EnableDelayedExpansion

        set /p "PLUGIN_NAME=Enter plugin name: "
        set /p "API_KEY=Enter plugin api key (The name of the dll export define): "

        echo plugin-name=!PLUGIN_NAME!>> ".plugin"
        echo api-key=!API_KEY!>> ".plugin"

    endlocal

exit /b 0

