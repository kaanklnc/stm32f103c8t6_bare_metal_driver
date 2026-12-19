@echo off
title OpenOCD Server - STM32F103C8T6 Blue Pill (localhost:3333)
set OPENOCD="C:\ST\STM32CubeIDE_2.2.0\STM32CubeIDE\plugins\com.st.stm32cube.ide.mcu.externaltools.openocd.win32_2.4.500.202604080855\tools\bin\openocd.exe"
set SCRIPTS="C:\ST\STM32CubeIDE_2.2.0\STM32CubeIDE\plugins\com.st.stm32cube.ide.mcu.debug.openocd_2.3.400.202606220929\resources\openocd\st_scripts"
echo Starting OpenOCD GDB server on localhost:3333 ...
echo Keep this window open while debugging in STM32CubeIDE. Press Ctrl+C to stop.
echo.
%OPENOCD% -s %SCRIPTS% -f "%~dp0openocd_bluepill.cfg"
pause
