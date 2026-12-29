@echo off
rem Builds the three files with the Visual Studio C++ tools (tested with Build Tools 2019, x64).
rem 1. Open an "x64 Native Tools Command Prompt".  2. set VISE=<folder of the VISE 0.9.0 source>  3. build.cmd
if "%VISE%"=="" echo Set VISE to the folder of the VISE 0.9.0 source first, for example: set VISE=C:\src\VISE-0.9.0& exit /b 1
set FLAGS=/nologo /LD /O2 /EHa /std:c++20 /utf-8 /W3 /MT /Brepro /I "%VISE%\sdk\include" /I "%VISE%\sdk\cpp\include"
cl %FLAGS% /Fe:faster-startup.asi       "%~dp0faster-startup.cpp"       /link /INCREMENTAL:NO /Brepro user32.lib || exit /b 1
cl %FLAGS% /Fe:faster-startup-early.dll "%~dp0faster-startup-early.cpp" /link /INCREMENTAL:NO /Brepro user32.lib || exit /b 1
ml64 /nologo /c /Fo winmm-functions.obj "%~dp0winmm-functions.asm" || exit /b 1
cl %FLAGS% /DFASTER_STARTUP_WINMM /Fe:winmm.dll "%~dp0faster-startup-early.cpp" winmm-functions.obj /link /DEF:"%~dp0winmm-functions.def" /INCREMENTAL:NO /Brepro user32.lib || exit /b 1
del /q winmm.lib winmm.exp winmm-functions.obj faster-startup.obj faster-startup.lib faster-startup.exp faster-startup-early.obj faster-startup-early.lib faster-startup-early.exp 2>nul
echo Done. Tequila: faster-startup.asi and .ini go into "plugins", faster-startup-early.dll into "mods" with the name xinput1_1.dll. (winmm.dll is the way 1.2.0 did it, no longer needed.)
echo VODKA: faster-startup.asi and .ini go into "plugins", faster-startup-early.dll into "mods".
echo larp-more-better: faster-startup.asi and .ini go into "bin\plugins", faster-startup-early.dll into "mods" with the name xinput1_1.dll.
