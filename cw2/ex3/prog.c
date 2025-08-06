#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdbool.h>
#include <sys/wait.h>

#define DATA_SIZE 16*1024*1024
	
char info[DATA_SIZE];
char data[DATA_SIZE] = {1};

int main() {
    printf("PID: %u\n", getpid());

    const long PAGE_SIZE = sysconf(_SC_PAGESIZE);
    printf("PAGE_SIZE: %ld\n", PAGE_SIZE);

    printf("#1 (press ENTER to continue)"); getchar();

    // a. Increase the resident set (Rss) by about 3MB in the .bss region.
    for (int i = 0; i < 3 * 1024 * 1024; i += PAGE_SIZE) {
        info[i] = 1;
    }
    //memset(info, 0, 3 * 1024 * 1024); (Another option)

    printf("#2 (press ENTER to continue)"); getchar();

    // b. Access 256 bytes of initialized data (.data) with maximum impact in Private Clean pages.
    int sum = 0;
    for (int i = 0; i < 256; i++) {
        sum += data[i*PAGE_SIZE];
    }

    printf("#3 (press ENTER to continue)"); getchar();

    // c. Reduce the Pss of non-initialized data (.bss) to around 1.5MB for 30 seconds, while keeping Rss.
    //madvise(info, 1.5 * 1024 * 1024, MADV_DONTNEED); <- Possibility worth checking out if we manage to make it work
    pid_t pid = fork();
    int res = 0;
    sleep(30);
    if(pid == 0){
		exit(EXIT_SUCCESS);
	} else {
		waitpid(pid, &res, 0);
	}
	
    printf("#4 (press ENTER to continue)"); getchar();

    // d. Execute a single operating system function that results in two new regions being added to the existing address space, one with code (~ 4KB) and one with data (~ 512KB).
    void *code_region = mmap(NULL, PAGE_SIZE, PROT_READ | PROT_EXEC, MAP_PRIVATE | MAP_ANON, -1, 0);
    void *data_region = mmap(NULL, 512 * 1024, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0); //FIXME: Is being inserted into existing region...

    printf("#5 (press ENTER to continue)"); getchar();

    // e. Increase Private dirty pages by about 128KB in the region for the data section created in d).
    memset(data_region, 1, 128 * 1024);

    printf("END (press ENTER to continue)"); getchar();

    return 0;
}


// para testar fazer -> cat /proc/"pid"/smaps
// para testar individual:
//  grep -i '<dado>' /proc/pid/smaps (dado aqui pode ser rss, Private_CLean, Private_Dirty, etc...
//  grep -c '<dado>' /proc/pid/smaps (conta quantas vezes os dados aparecem. Pode-se usar com rw-p e r-xp para contar as regioes .code / .data
//  grep -A '<x>' <dados> /proc/pid/smaps (mostra os x elementos a partir do dado. Pode-ser usado com rw-p e rx-p para mostar apenas os proximos x dados das regioes .code/.data. 4 mostra até Rss por exemplo. 
