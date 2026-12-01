@echo off
cd /d %~dp0
 echo =============================================
 echo   SMARTFLOW - SMART TRAFFIC SYSTEM
 echo =============================================
 where py >nul 2>nul
 if errorlevel 1 (echo Python launcher not found. Install Python 3.10+ & pause & exit /b 1)
 py -m pip install -r requirements.txt
 echo.
 echo Checking C compiler...
 where gcc >nul 2>nul
 if errorlevel 1 (
   echo GCC not found. Install MinGW-w64 and add its bin folder to PATH.
   echo Then reopen this window and run run.bat again.
   pause
   exit /b 1
 )
 py backend\app.py
 pause
