@echo off
rem Double-click launcher for build.ps1 (no execution-policy friction).
rem   build.bat             -> test build (update.inf untouched)
rem   build.bat -Release    -> release build (bumps update.inf)
rem   build.bat -Target WS_LCD154   -> a 1.54" board build (WS_LCD154, SP_LCD154 or All)
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0build.ps1" %*
pause
