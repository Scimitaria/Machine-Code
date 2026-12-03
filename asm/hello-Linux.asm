; Linux x86-64

section .rodata
    msg db "Hello, World!", 10    ; Define string with newline (ASCII 10)
    len equ $ - msg               ; Calculate string length
section .text
  global _start
	_start:
    MOV RAX, 1  ; System call number for sys_write
    MOV RDI, 1  ; File descriptor 1 (stdout)
    MOV RSI, msg   ; Pointer to the message
    MOV RDX, len   ; Message length
    syscall        ; Invoke the kernel

    ; sys_exit(0)
    MOV RAX, 60    ; System call number for sys_exit
    XOR RDI, RDI   ; Exit status 0
    syscall        ; Invoke the kernel
