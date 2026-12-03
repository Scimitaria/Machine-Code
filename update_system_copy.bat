@echo off
:: Need to add C:\bin\ to PATH for this to work
gcc /O2 /DNDEBUG /flto *.c -o C:\bin\mc.exe