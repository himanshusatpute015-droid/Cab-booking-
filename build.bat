@echo off
setlocal
echo =========================================================
echo Compiling Cab Booking System (MinGW GCC / C++14)...
echo =========================================================

echo [1/2] Compiling Cab Booking Console App (CabBookingApp.exe)...
g++ -std=c++14 -O2 Person.cpp Customer.cpp Driver.cpp Cab.cpp MiniCab.cpp SedanCab.cpp SUVCab.cpp CabFactory.cpp Trip.cpp UIAnimations.cpp BookingManager.cpp main.cpp -o CabBookingApp.exe
if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] CabBookingApp.exe compilation failed!
    exit /b %ERRORLEVEL%
)

echo [2/2] Compiling Pure C++ Native Web Server (CabWebServer.exe)...
g++ -std=c++14 -O2 Person.cpp Customer.cpp Driver.cpp Cab.cpp MiniCab.cpp SedanCab.cpp SUVCab.cpp CabFactory.cpp Trip.cpp UIAnimations.cpp BookingManager.cpp CabWebServer.cpp -lws2_32 -o CabWebServer.exe
if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] CabWebServer.exe compilation failed!
    exit /b %ERRORLEVEL%
)

echo.
echo =========================================================
echo Build Successful!
echo - Console Mode: Run CabBookingApp.exe
echo - Web GUI Mode: Run start_server.bat (100%% Pure C++ Backend)
echo =========================================================
