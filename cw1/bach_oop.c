#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

#define NUM_ARGS 7
#define ARG_MAX_LENGTH 31
#define NUM_COM 10
#define COM_MAX_LENGTH 63
#define NUM_FILE 5
#define FILE_MAX_LENGTH 127
#define INPUT_SIZE NUM_COM*((NUM_ARGS*ARG_MAX_LENGTH)+(NUM_FILE*FILE_MAX_LENGTH)+COM_MAX_LENGTH)*2

/******************/
/**UTIL FUNCTIONS**/
/******************/
char* charToString(char c){
	char* str = malloc(2 * sizeof(char));
	str[0] = c;
	str[1] = '\0';
	return str;
}

/*****************/
/**OBJECT SETUP***/
/*****************/
enum Redirection{
	APPEND,
	READ_INPUT,
	REDIRECT_OUTPUT, 
    REDIRECT_INPUT, 
    NONE,
};

typedef enum Redirection Redirection;

struct FileRedirection{
	Redirection redirection;
	char file_name[FILE_MAX_LENGTH];
};

typedef struct FileRedirection FileRedirection;

struct Command{
	char command[COM_MAX_LENGTH];
	char *args[NUM_ARGS];
	FileRedirection *redirections[NUM_FILE];
};

typedef struct Command Command;

/********************/
/**OBJECT FUCNTIONS**/
/********************/
char* getRedirectionRepresenation(Redirection redirect){
	switch(redirect){
		case APPEND:
			return ">>";
		case READ_INPUT:
			return "<<";
		case REDIRECT_INPUT:
			return "<";
		case REDIRECT_OUTPUT:
			return ">";
		default:
			return "";
	}
}

Redirection getRedirection(char* redirect){
	if(strcmp(redirect, ">>") == 0) return APPEND;
	if(strcmp(redirect, "<<") == 0) return READ_INPUT;
	
	if(strlen(redirect) == 1){
		switch(redirect[0]){
			case '>': return REDIRECT_OUTPUT;
			case '<': return REDIRECT_INPUT;
			default: return NONE;
		}
	}
	return NONE;
}

bool isRedirection(char* redirect){
	return getRedirection(redirect) != NONE;
}

struct Command* getCommandsFromInput(char* input, int* commandNum){		
	char* str = strtok(input, " ");
	int cmd_index = 0;
	int arg_index = 0;
	int redir_index = 0;
	
    Command* commands = malloc(NUM_COM * sizeof(Command));
	char oldStr[ARG_MAX_LENGTH] = "";
	
	while(str != NULL){
		if(str[0] == '|'){ //Pipe found, start new command
			cmd_index++;
			arg_index = 0;
			redir_index = 0;
		}
		else if (isRedirection(str)){ //Redirection found, check if valid and if so assign it
			char* file = strtok(NULL, " ");
			if(strlen(commands[cmd_index].command) == 0){ //Command exists validation
				fprintf(stderr, "error: Redirection %s occurred before command\n", str);
				return NULL;
			} else if(file == NULL){ //File exists validation
				fprintf(stderr, "error: No file passed after redirection %s\n", str);
				return NULL;
			} else if(file[0] == '|'){
				fprintf(stderr, "error: Pipe occcurred right after redirection %s\n", oldStr);
				return NULL;
			} else if(isRedirection(file)){ //File name validation (no 2 redirections in a row)
				fprintf(stderr, "error: Unexpected redirection, %s after %s\n", file, str);
				return NULL;
			}
			
			Redirection redirection = getRedirection(str);
			commands[cmd_index].redirections[redir_index] = malloc(sizeof(FileRedirection));
			commands[cmd_index].redirections[redir_index]->redirection = redirection;
			strcpy(commands[cmd_index].redirections[redir_index++]->file_name, file);
		} else{
			if(strlen(commands[cmd_index].command) == 0) strcpy(commands[cmd_index].command, str); //Command Initial Setup
			commands[cmd_index].args[arg_index] = malloc(ARG_MAX_LENGTH); //Argument Assignment
			strcpy(commands[cmd_index].args[arg_index++], str); 
		}
		str = strtok(NULL, " ");
	}
	*commandNum = cmd_index;
	if(strlen(commands[cmd_index].command) > 0) (*commandNum)++;
	return commands;
}	


/**********************/
/**TERMINAL FUNCTIONS**/
/**********************/
void printCommands(Command* commands, int commandNum){
	printf("commands...\n");
	for (int cmd = 0; cmd < commandNum; cmd++){	
		printf("%d. %s ", cmd+1, commands[cmd].command);
		for (int arg = 0; arg < NUM_ARGS && commands[cmd].args[arg] != NULL; arg++) {
			printf("%s ", commands[cmd].args[arg]);
		}
		for (int redir = 0; redir < NUM_FILE && commands[cmd].redirections[redir] != NULL; redir++){
			FileRedirection fr = *commands[cmd].redirections[redir];
			printf("%s %s ", getRedirectionRepresenation(fr.redirection), fr.file_name);
		}
		printf("\n");
	}
}

void removeExtraBlankSpaces(char* input){
	int length = strlen(input);
	int x = 0; int y = 0;
	char temp[length*2];
		
	while(x < length){
		//Skip spaces
		if(input[x] == ' ') {
			x++;
			continue;
		}
		temp[y++] = input[x++];
		
		
		//If current is space then add a space (command separator)
		if(x < length && input[x] == ' ') temp[y++] = ' ';
		else if(x > 0 && x < length){
			bool lastRedirect = isRedirection(charToString(input[x-1]));
			bool currRedirect = isRedirection(charToString(input[x]));
			//if current is redirect and last wasn't or vice-versa add a space. (redirect separator | a>>b -> a >> b)
			if(lastRedirect ^ currRedirect || input[x-1] == '|' || input[x] == '|') temp[y++] = ' '; 
			//if more than 2 redirection characters in a row then break it into a seperate redirection (<<<< -> << <<)
			else if(x > 1 && isRedirection(charToString(temp[y-2]))) temp[y++] = ' ';
		} 
	}
	while(y > 0 && temp[y-1] == ' ') y--;
		
	temp[y] = '\0';
	
	strcpy(input, temp);
}

char* getUserInput(char* input){
	printf("$_");
	fgets(input, INPUT_SIZE, stdin);
	size_t length = strlen(input);
	input[length - 1] = '\0';
	return input;
}

/******************/
/**EXEC FUNCTIONS**/
/******************/
int handleInputRedirection(char* file_name){
	int fd0 = open(file_name, O_RDONLY);
	if (fd0 < 0){
		fprintf(stderr, "Couldn't find file %s\n", file_name);
		return -1;
	}
	dup2(fd0, 0);
	close(fd0);
	return 0;
}

int handleOutputRedirection(char* file_name){
	int fd1 = open(file_name, O_CREAT | O_TRUNC | O_WRONLY, 0644);
	dup2(fd1, 1);
	if (fd1 < 0){
		fprintf(stderr, "Couldn't find/create file %s\n", file_name);
		return -1;
	}
	close(fd1);
	return 0;
}

int handleRedirection(struct Command command){
	for (int redir = 0; command.redirections[redir] != NULL; redir++){
		FileRedirection fr = *command.redirections[redir];
		switch(fr.redirection){
			case REDIRECT_INPUT: {
				int res = handleInputRedirection(fr.file_name);
				if (res == -1) exit(EXIT_FAILURE);
				return 0;
			}
			case REDIRECT_OUTPUT: {
				int res = handleOutputRedirection(fr.file_name);
				if (res == -1) exit(EXIT_FAILURE);
				return 0;
			}
			default: {
				fprintf(stderr, "error: Redirection %s not yet implemented\n", getRedirectionRepresenation(fr.redirection));
				return -1;
			}
		}
	}
}

void handlePipeInput(int *pipefd){
	close(pipefd[1]);
	dup2(pipefd[0], 0);
	close(pipefd[0]);
}

void handlePipeOutput(int *pipefd){
	close(pipefd[0]);
	dup2(pipefd[1], 1);
	close(pipefd[1]);
}

void handleExecutionOrder(struct Command* commands, int commandNum){
	if (commandNum == 1){ //If there's only 1 command, execute instantly
		if(handleRedirection(commands[0]) == -1) exit(EXIT_FAILURE);
		execvp(commands[0].command, commands[0].args);
		return;
	}
	else{ //If there's more than 1 command, pipes need to be setup
		//Might be possible to just use 2 pipes (EX: a -1- b -2- c -1- d etc...). Talk with the teacher and ask if it's something worth pursuing
		int pipefds[commandNum-1][2];
		for(int i = 0; i < commandNum - 1; i++) pipe(pipefds[i]); //creating 1 less pipe than the number of cmds (ex: cmd1 -1- cmd2 -2- cmd3 / 3 cmds = 2 pipes)
		pid_t pids[commandNum]; //we will have 1 process for each commandNum that we will need to wait for.
		
		for(int cmd = 0; cmd < commandNum; cmd++){
			pid_t pid = fork(); //create a child for each command
			if(pid == 0){
				if(handleRedirection(commands[cmd]) == -1) exit(EXIT_FAILURE);
				if(cmd > 0) handlePipeInput(pipefds[cmd-1]); //EX: cmd 1 stdin -> pipe0 write
				if(cmd < commandNum - 1) handlePipeOutput(pipefds[cmd]); //EX: cmd 0 stdout -> pipe0 read 
				
				for (int i = 0; i < commandNum - 1; i++) { 
					//Must close all pipes otherwise it enters deadlock (Not sure why it does so even after closing the ends being used by the pr, read about it online, ask teacher to explain).
                    close(pipefds[i][0]);
                    close(pipefds[i][1]);
                }
				
				execvp(commands[cmd].command, commands[cmd].args); //Pipe is blocking so, command will start executing and then wait for another to write into the pipe.
			} else{
				pids[cmd] = pid;
			}
		} 
		for (int i = 0; i < commandNum - 1; i++) { 
			//Must close all pipes otherwise it enters deadlock (Not sure why given we aren't even using the pipes in the parent process ._.), ask teacher.
            close(pipefds[i][0]);
            close(pipefds[i][1]);
        }
		
		for(int process = 0; process < commandNum; process++) {
			int res = 0;
			waitpid(pids[process], &res, 0);
			if (!WIFEXITED(res)) exit(EXIT_FAILURE);
		}
		return;
	}
}


/******************/
/**TEST FUCNTIONS**/
/******************/
void isRedirectionTest(){
	bool res = isRedirection(">>");
	printf(">> is Redirection? %s - Expectation: true\n", res ? "true": "false");
	
	res = isRedirection(">");
    printf("> is Redirection? %s - Expectation: true\n", res ? "true" : "false");

    res = isRedirection("<");
    printf("< is Redirection? %s - Expectation: true\n", res ? "true" : "false");

    res = isRedirection("=");
    printf("= is Redirection? %s - Expectation: false\n", res ? "true" : "false");
}

void isRedirectionTestManual(){
	while(true){
		char input[INPUT_SIZE];
		getUserInput(input);
		bool res = isRedirection(input);
		printf(">> is Redirection? %s\n", res ? "true": "false");
	}
}

void commandCorrectlySetupTest(){
	while(true){
		char input[INPUT_SIZE];
		getUserInput(input);
		removeExtraBlankSpaces(input);
		int commandNum = 0;
		struct Command* commands = getCommandsFromInput(input, &commandNum);
		
		printCommands(commands, commandNum);
	}
}

/**********/
/** MAIN **/
/**********/

int bach(){
	while(true){
		char input[INPUT_SIZE];
		getUserInput(input);
		removeExtraBlankSpaces(input);
		int commandNum = 0;
		struct Command* commands = getCommandsFromInput(input, &commandNum);
		if(commandNum > 0){
			pid_t pid = fork();
			if(pid == 0) handleExecutionOrder(commands, commandNum);
			else{
				int res = 0;
				waitpid(pid, &res, 0);
			}
		}
	}
}

int tests(){
	//isRedirectionTest();
	//isRedirectionTestManual();
	//commandCorrectlySetupTest();
	return 0;
}

int main(){
	bach();
	//tests();
}
