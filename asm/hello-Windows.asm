; Windows x86-64

extrn GetStdHandle : proc
extrn WriteConsoleA : proc

.data
    msg db "Hello, World!", 10    ; Define string with newline (ASCII 10)
    len equ $ - msg               ; Calculate string length
    written dq 0
.code
  main proc
    SUB RSP, 56                 ; 32 shadow + 8 for 5th arg + 16 alignment

    MOV ECX, -11                ; STD_OUTPUT_HANDLE (-11)
    call GetStdHandle           ; Handle returned in RAX

    MOV RCX, RAX               ; 1st arg: hConsoleOutput
    LEA RDX, msg               ; 2nd arg: lpBuffer
    MOV R8D, msg_len           ; 3rd arg: nNumberOfCharsToWrite
    LEA R9, written            ; 4th arg: lpNumberOfCharsWritten
    MOV qword ptr [RSP+32], 0  ; 5th arg: lpReserved (NULL)
    call WriteConsoleA

    RET
main endp
end