@echo off
rem flycast で ELF を直接起動する
if not exist "%~dp0romdisk_sample.elf" call "%~dp0build.bat"
start "" "C:\flycast\flycast.exe" "%~dp0romdisk_sample.elf"
