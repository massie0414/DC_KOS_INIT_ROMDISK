@echo off
rem DreamSDK の bash 環境で make を実行する
set MSYSTEM=MSYS
set CHERE_INVOKING=1
C:\DreamSDK\usr\bin\bash.exe -lc "cd '%~dp0' && make %*"
