@echo off
cd /d "%~dp0"
title Cab Express India - C++ Web Server
echo ============================================================
echo  Starting Cab Express India - 100%% Pure C++ Web Server...
echo ============================================================
echo.

if not exist CabWebServer.exe (
    echo [INFO] CabWebServer.exe not found! Building first...
    call build.bat
    if errorlevel 1 (
        echo [ERROR] Build failed! Check compiler errors above.
        pause
        exit /b 1
    )
)

echo [OK] Launching browser at http://localhost:8080/
start http://localhost:8080/

echo [OK] Starting C++ Server on port 8080...
echo (Keep this window open while using the application)
echo.
CabWebServer.exe 8080
if errorlevel 1 (
    echo.
    echo [ERROR] Server exited with an error code.
)
pause
