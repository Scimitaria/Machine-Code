# Machine-Code
Experimenting with parsing and executing raw machine code on macOS ARM64

---

## Usage
### Installation:
Run `update_system_copy` to install `mc` on your computer.

### One-time usage:
See documentation for `run` and `gen` for one-time, non-installation usage.

---

## Scripts
The repository contains the following Zsh scripts:
- `run`: takes a path from `/bin/` and runs a machine code file. Runs `/bin/math/calc/prnc.s` by default.
- `gen`: runs the generator.
- `run_asm`: takes a path from `/asm/` and runs an assembly file.
- `decomp`: takes a path from `/asm/` and disassembles an assembly file into machine code.
- `update_system_copy`: compiles runner into `/usr/local/bin/mc` for shebang execution

---

## Generation

`generator/generator.c` contains a number of functions which can be used to generate machine code instructions. The operations currently supported are:
- `NOP`
- `RET`
- `SVC 0x80`
- `MOV`
- `ADR`
- `ADD`
- `SUB`
- `MUL`
- `UDIV`
- `MSUB`
- `CMP`
- `B`
- `B.COND`
- `CBZ`
- `STRB`
- `LDRB`

The functions can be called in `main` and printed with `print_binary` and `print_hex`. The generator can then be run with `gen`.

---

## Execution

Execution has two phases: 
- `parser.c` assembles a file into a `u_int32_t` array
- `runner.c` executes the program on JIT-allocated memory. 

This process can be shortcut with `run`, which takes a path from `/bin/` to a file.

ARM64 Assembly files are stored in `/asm/`, with the `.asm` extension.

Machine code files are stored in `/bin/`, with the following subfolders:
- `/cmd/`: basic command examples
- `/flow/`: control flow examples
  - `/cond/`: conditional jumps
- `/io/`: I/O examples
  - `/conv/`: type conversions for numeric printing
- `/math/`: mathematical operations
  - `/calc/`: CLI calculator prototypes

Hex files have the `.s` extension, while binary files have `.bin.s`. The hex files have more documentation.

This interpreter is now shebang compatible! You can execute machine code files as scripts, eg:
```
gcc *.c -o /usr/local/bin/mc
chmod 755 bin/io/print.s
./bin.io/print.s
```
And, at the top of print.s:
```
#!/usr/local/bin/mc
```
```update_system_copy``` automates this process.

---

## ASM Parsing

`gen` can take a filepath from `/asm/` as an argument, which will cue `asm_parser.c` to disassemble it.

---

## Alt OS Notes

By default this program is designed for Apple Silicon ARM64 machine code.  
The executable has been extended to work with Linux and Windows x86 machine code.  
The Linux version has been lightly tested and works.  
The Windows version *theoretically* works, but can't be tested on complex programs reliably due to the dynamic nature of IAT call addresses.
