### Exercise 2

**a) List and explain the sequence of calls performed by the program in x86-64/prog.s**

The openat system call (syscall 257) opens the file /etc/os-release in read-only mode. The returned file descriptor is stored in %rax and moved to %r15 for future use.

The read system call (syscall 8) reads 2 bytes from the file descriptor stored in %r15. The result (number of bytes read) is stored in %rax and copied to %r14.

Explanation: The mmap system call (syscall 9) maps 2 bytes from the file into memory, making it readable and private. The mapped address is stored in %rax and saved in %r19.

Explanation: The write system call (syscall 1) writes the content from the memory-mapped address to standard output.

Explanation: The exit_group system call (syscall 231) terminates the program with an exit code of 0.

return :

PRETTY_NAME="Ubuntu 24.04.1 LTS"
NAME="Ubuntu"
VERSION_ID="24.04"
VERSION="24.04.1 LTS (Noble Numbat)"
VERSION_CODENAME=noble
ID=ubuntu
ID_LIKE=debian
HOME_URL="https://www.ubuntu.com/"
SUPPORT_URL="https://help.ubuntu.com/"
BUG_REPORT_URL="https://bugs.launchpad.net/ubuntu/"
PRIVACY_POLICY_URL="https://www.ubuntu.com/legal/terms-and-policies/privacy-policy"
UBUNTU_CODENAME=noble
LOGO=ubuntu-logo


