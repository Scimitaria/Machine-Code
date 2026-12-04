#include "parser.h"

#if defined(_Win32) || defined(_Win64) || defined(__MINGW32__) || defined(__MINGW64__)
    #define WIN32_LEAN_AND_MEAN
    #define NOMINMAX
    #include <windows.h>
    int exec(char* fpath){
        uint8_t* machine_code = parse(fpath);
        size_t MC_SIZE = sizeof(uint8_t)*current_size;

        void *exec_mem = VirtualAlloc(NULL, MC_SIZE, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);

        if (exec_mem == NULL) {
            printf("VirtualAlloc failed: %lu\n", GetLastError());
            return 1;
        }

        memcpy(exec_mem, machine_code, MC_SIZE);

        FlushInstructionCache(GetCurrentProcess(), exec_mem, MC_SIZE);

        typedef int (*mc_func)();
        mc_func func = (mc_func) exec_mem;
        int r = func();

        VirtualFree(exec_mem, 0, MEM_RELEASE);
        free(machine_code);

        return r;
    }
#elif defined(__linux__)
    #include <sys/mman.h>

    int exec(char* fpath){
        uint8_t* machine_code = parse(fpath);
        size_t MC_SIZE = sizeof(uint8_t)*current_size;

        void *mem = mmap(
            NULL,                               // Let the kernel choose the address
            MC_SIZE,                            // Size of the allocation
            PROT_READ | PROT_WRITE | PROT_EXEC, // Memory permissions (RWX)
            MAP_PRIVATE | MAP_ANONYMOUS,        // Private mapping not backed by a file
            -1,                                 // No file descriptor
            0                                   // No offset
        );

        if (mem == MAP_FAILED) {
            perror("mmap failed");
            return 1;
        }

        memcpy(mem, machine_code, MC_SIZE);

        int (*func)(void) = mem;
        int r = func();

        munmap(mem, MC_SIZE);
        free(machine_code);

        return r;
    }
#else //Mac, we hope
    #include <sys/mman.h>

    int exec(char* fpath){
        uint32_t* machine_code = parse(fpath);
        size_t MC_SIZE = sizeof(uint32_t)*current_size;

        // Allocate isolated memory page for rwx in JIT
        //       starting addr, size,        read | write, local to process | unshared | allows toggle between w,x via JIT
        void *mem = mmap(NULL, MC_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON | MAP_JIT, -1, 0);

        // Copy bytes to the executable memory space
        memcpy(mem, machine_code, MC_SIZE);

        //clear instruction cache
        __builtin___clear_cache(mem, (char *)mem + MC_SIZE);

        //change allocated memory to have Execute permissions
        if (mprotect(mem, MC_SIZE, PROT_READ | PROT_EXEC) != 0) perror("mprotect");

        // Cast memory address to a function pointer and execute it
        int (*func)(void) = mem;
        int r = func();

        //free allocated memory
        free(machine_code);
        if(munmap(mem,MC_SIZE)!=0) perror("munmap");

        return r;
    }
#endif

int main(int argc, char *argv[]) {
    //TODO: check flag for bin/hex, default to parse if not
    //x86: getc(file); ((c=getc(file))=='x'||c==' ') ? parseHex() : parseBinary();
    //ARM: same thing but get 8 times
    printf("Return code: %d\n", exec(argv[1]));
    return 0;
}