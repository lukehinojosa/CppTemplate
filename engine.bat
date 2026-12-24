@echo off
rem Tells the editor that's open what to do, such as: engine play start. "engine open" starts it, and "engine" lists it all.
setlocal
set "program=%~dp0build\windows-release-vulkan\bin\engine.exe"
if not exist "%program%" set "program=%~dp0build\windows-debug-vulkan\bin\engine.exe"
if exist "%program%" goto run
echo The engine hasn't been built yet. build.ps1 does that. 1>&2
exit /b 3
:run
"%program%" %*
