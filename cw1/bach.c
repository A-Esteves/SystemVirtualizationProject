#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdbool.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <fcntl.h>


char *trim(char *str) {
    char *end;

    while (isspace((unsigned char)*str)) str++;

    if (*str == 0)
        return str;

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    *(end + 1) = 0;

    return str;
}

/*  A estrutura usada é a seguinte ->
 *  commands -> command[0] = cat ; command[1] = greap;
 *  commandargs -> command[0][0] = cat ; command[0][1] = text.txt | command[1][0] = greap ; command[1][1] = abc;
 *  No final de cada argumentos é adicionado um argumento a null para usar no exec
 */

int getcommand(char input[], char *commands[], char **commandargs[], size_t max_size) {
    int i = 0;

    fgets(input, 100, stdin);

    char *command = strtok(input, "|");

    while (command != NULL && i < max_size) {
        commands[i++] = trim(command);
        command = strtok(NULL, "|");
    }

    for (int j = 0; j < i; j++) {
        //printf("COMMAND : %s\n", commands[j]);
        char *comand = strtok(commands[j], " ");
        int k = 0;

        commandargs[j] = malloc(max_size * sizeof(char*)); // É necessário ser um array de arrays para executar os comandos 

        while (comand != NULL && k < 10) {
            commandargs[j][k++] = trim(comand); 
            comand = strtok(NULL, " ");
        }
        commandargs[j][k] = NULL;         // Exec precisa do ultimo terminador a null
    }
    return i;
}


/*
 * Array commandos inteiros (cat abc.text, greap gpx) separa por |  ->commands
 * Arrays de arrays ((cat,abc.text),(greap,gpx)) separa por espacos -> comandargs
 * prog (cat , (cat,abc.text))     prog (greap,(greap,gpx))
 */

void redirectionsHandler(char *args[]) {
    for (int i = 0; args[i] != NULL; i++) {
        if (strcmp(args[i], ">") == 0) {
            int fd = open(args[i + 1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
            dup2(fd, STDOUT_FILENO);
            close(fd);
            args[i] = NULL;
        } else if (strcmp(args[i], ">>") == 0) {
            int fd = open(args[i + 1], O_WRONLY | O_CREAT | O_APPEND, 0644);
            dup2(fd, STDOUT_FILENO);
            close(fd);
            args[i] = NULL;
        } else if (strcmp(args[i], "<") == 0) {
            int fd = open(args[i + 1], O_RDONLY);
            dup2(fd, STDIN_FILENO);
            close(fd);
            args[i] = NULL;
        }
    }
}


void simplefork(char *command, char *args[]) {
    pid_t pid = fork();
    if (pid == 0) {
        // Handle redirections
        redirectionsHandler(args);
        if (execvp(command, args) == -1) {
            perror("Error executing command");
        }
    } else {
        wait(NULL);
    }
}


//pipefd[0] : the file descriptor to read bytes from the pipe
//pipefd[1] : the file descriptor to write bytes to the pipe

int main() {
    printf("\n");
    printf("Bach Starting...\n");
    char input[100];
    size_t max_size = 10;
    char *commands[max_size]; // Array to store up to 10 commands
    char **commandargs[max_size]; // Array for up to 10 arguments for each command


    while (true) {
        printf("$  ");
        int nOfCommands = getcommand(input, commands, commandargs, max_size); // Retorna o número de comandos

        if (nOfCommands == 1) {
            // Fast Path
            simplefork(commands[0], commandargs[0]);
            continue;
        }

        int pipefd[2];   // Para cada par de processos, precisamos de um pipe
        int resPipe = -1; // Inicialmente nenhum pipe foi lido

        for (int i = 0; i < nOfCommands; i++) {
            // Criar um pipe se não for o último comando
            if (i < nOfCommands - 1) {
                if (pipe(pipefd) == -1) {
                    perror("pipe");
                    exit(EXIT_FAILURE);
                }
            }

            pid_t pid = fork();

            if (pid == 0) {
                // Código do filho

                // Se não for o primeiro comando, redireciona a entrada para o pipe anterior
                if (resPipe != -1) {
                    dup2(resPipe, 0);  
                }

                // Se não for o último comando, redireciona a saída para o pipe atual
                if (i < nOfCommands - 1) {
                    dup2(pipefd[1], 1); 
                    close(pipefd[1]);   // Fecha o descritor de escrita no pipe
                }

                // Fechar os descritores de leitura/escrita do pipe atual no processo filho
                close(pipefd[0]);

                // Tratar das redireções se houver
                redirectionsHandler(commandargs[i]);

                // Executar o comando
                if (execvp(commands[i], commandargs[i]) == -1) {
                    perror("Error executing command");
                }
            } else {
                // Código do pai
                close(pipefd[1]);  // Fecha o descritor de escrita do pipe atual no pai
                resPipe = pipefd[0];  // O lado de leitura deste pipe será usado no próximo comando
                // Espera pelo filho
                wait(NULL);
            }
        }
    }
    return 0;
}

