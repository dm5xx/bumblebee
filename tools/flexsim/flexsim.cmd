@echo off
rem FlexRadio simulator for Bumblebxx: double-click or run from a terminal. Needs Node.js.
node "%~dp0flexsim.js" %*
if errorlevel 1 pause
