@echo off
:: Need to add C:\bin\ to PATH for this to work
cl /O2 /DNDEBUG /GL *.c /Fe:C:\bin\mc.exe /link /LTCG