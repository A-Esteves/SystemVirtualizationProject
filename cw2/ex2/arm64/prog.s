        .section .rodata

data:   .byte  47, 101, 116,  99
        .byte  47, 111, 115,  45
        .byte 114, 101, 108, 101
        .byte  97, 115, 101,   0
        .byte  73,  83,  69,  76

        .text
        .globl _start
_start:
        mov x0, #-100                // AT_FDCWD for openat
        ldr x1, =data             // Load address of data
        mov x2, #0                // Flags (O_RDONLY)
        mov w8, #56               // Syscall number for openat
        svc #0

        mov x21, x0               // Store file descriptor in x21

        // Ajustar lseek para SEEK_END
        mov w2, #2                // Whence (SEEK_END)
        mov x1, #0                // Offset (0)
        mov x0, x21               // File descriptor
        mov w8, #62               // Syscall number for lseek
        svc #0

        mov x20, x0               // Store result (number of bytes read) in x20

        mov x0, #0                // addr (NULL for mmap)
        mov x5, #0                // Offset (0)
        mov x2, #1                // PROT_READ
        mov x3, #2                // MAP_PRIVATE
        mov x1, x20               // Length (number of bytes to map)
        mov x4, x21               // File descriptor from openat
        mov w8, #222              // Syscall number for mmap
        svc #0

        mov x19, x0               // Store result address in x19

        mov x1, x19               // Address to write
        mov x2, x20               // Number of bytes to write
        mov x0, #1                // File descriptor (1 for stdout)
        mov w8, #64               // Syscall number for write
        svc #0

        mov x0, #0                // Exit code (0)
        mov w8, #94               // Syscall number for exit_group
        svc #0

        .end
