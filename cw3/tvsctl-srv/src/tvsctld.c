#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

/**
 * Objetivos Inciais para o srv ->
 * 	-	IDEIA INICIAL ERRADA -> criar um socket, configurar endereço e associar o caminho
 *  -   Usar o caminho /etc/systemd/system/tvsctld.socket para obter o descritor do socket
 * 	-	receber requests ( ainda não ter em conta as permissões ) listen e accept
 * 	-	executar os scripts correspondesntes aos pedidos
 * 	-	retornar a resposta
*/

#define SOCKET_PATH "/run/isel/tvsctld/request"
#define BUFFER_SIZE 256

// Executa o script na VM
void execute_script(const char *command) {
    char script_command[BUFFER_SIZE];
    snprintf(script_command, sizeof(script_command), "/opt/isel/tvs/tvsctl-srv/bin/scripts/%s", command);
    printf("Script usado: %s\n", script_command);
    system(script_command);
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_un addr;
    char buffer[BUFFER_SIZE];

    printf("Starting tvsctld server...\n");
    if ((server_fd = socket(AF_UNIX, SOCK_STREAM, 0)) == -1) {
        perror("socket error");
        exit(EXIT_FAILURE);
    }

    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) - 1);

    // Para ter a certeza que já não está a ser usado noutra instância
    unlink(SOCKET_PATH);

    if (bind(server_fd, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
        perror("bind error");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 5) == -1) {
        perror("listen error");
        exit(EXIT_FAILURE);
    }

    // Inicio de loop
    while (1) {
        if ((client_fd = accept(server_fd, NULL, NULL)) == -1) {     // accept funciona como um await
            perror("accept error");
            continue;
        }

        int num_read = read(client_fd, buffer, sizeof(buffer) - 1);
        if (num_read > 0) {
            buffer[num_read] = '\0';
            execute_script(buffer);
        }

        close(client_fd);
    }

    close(server_fd);
    unlink(SOCKET_PATH);
    return 0;
}

