; Windows x86-64

extern _GetStdHandle@4
extern _WriteConsoleA@20

section .data
    msg db "Hello, World!", 13, 10 ; Define string with newline (ASCII 10)
    len equ $ - msg                ; Calculate string length
section .bss
    written dq 0
section .text
  .global _main
  _main:
    SUB RSP, 56                 ; 32 shadow + 8 for 5th arg + 16 alignment

    MOV ECX, -11                ; STD_OUTPUT_HANDLE (-11)
    call _GetStdHandle          ; Handle returned in RAX

    MOV RCX, RAX               ; 1st arg: hConsoleOutput
    LEA RDX, msg               ; 2nd arg: lpBuffer
    MOV R8D, len               ; 3rd arg: nNumberOfCharsToWrite
    LEA R9, written            ; 4th arg: lpNumberOfCharsWritten
    MOV qword [RSP+32], 0      ; 5th arg: lpReserved (NULL)
    call _WriteConsoleA

    RET
main endp
end