#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

/**
 * Objetivos Inciais para o cli ->
 * 	-	conectar ao socket na diretoria /run/isel/tvsctld/request
 * 	-	fazer I/O dos pedidos do cliente
 *  -	ver a resposta do lado do servidor	
 */

#define SOCKET_PATH "/run/isel/tvsctld/request"
#define BUFFER_SIZE 256

int main(int argc, char *argv[]) {
    // These must always be the first instructions. DON'T EDIT
	close(0); open("/dev/null", O_RDONLY);       // DON'T EDIT

    int sock_fd;
    struct sockaddr_un addr;
    char buffer[BUFFER_SIZE];

    if (argc < 2) {
        fprintf(stderr, "Comando usado: %s \n", argv[0]);
        exit(EXIT_FAILURE);
    }

    if ((sock_fd = socket(AF_UNIX, SOCK_STREAM, 0)) == -1) {
        perror("socket error");
        exit(EXIT_FAILURE);
    }

    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) - 1);

    if (connect(sock_fd, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
        perror("connect error");
        exit(EXIT_FAILURE);
    }

    snprintf(buffer, sizeof(buffer), "%s", argv[1]);
    for (int i = 2; i < argc; i++) {
        strncat(buffer, " ", sizeof(buffer) - strlen(buffer) - 1);
        strncat(buffer, argv[i], sizeof(buffer) - strlen(buffer) - 1);
    }

    printf("Comando : %s\n", buffer);
    fflush(stdout);

    if (write(sock_fd, buffer, strlen(buffer)) == -1) {
        perror("write error");
        exit(EXIT_FAILURE);
    }

    close(sock_fd);
    return 0;
}