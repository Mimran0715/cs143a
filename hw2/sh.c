#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <string.h>
#include <assert.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <errno.h>
#include <dirent.h>
#include <regex.h> 

#define SH_TOK_BUFSIZE 64
#define SH_TOK_DELIM " \t\r\n\a"
#define PIPE_DELIM "|"
#define MAX_TOK 100
#define DEBUG 0
#define SEMI_DELIM ";"
#define char_size sizeof(char*)
#define SLASH_DELIM "/"

char **sh_split_line(char *line, int flag)
{
	//printf("IN split-line %s\n", line);
	int bufsize = SH_TOK_BUFSIZE;
	int position = 0;
	char **tokens = malloc(bufsize * sizeof(char *));
	char *token, **tokens_backup;

	if (!tokens) {
		fprintf(stderr, "sh: allocation error\n");
		exit(EXIT_FAILURE);
	}
	if(flag == 0){
		token = strtok(line, SH_TOK_DELIM);
	}
	else if(flag == 1){
		token = strtok(line, PIPE_DELIM);
	}
	else if(flag == 2){
		token = strtok(line, SEMI_DELIM);
	}
	else if(flag == 3){ //only working for forward slash directories
		token = strtok(line, SLASH_DELIM);
	}
	while (token != NULL) {
		tokens[position] = token;
		position++;

		if (position >= bufsize) {
			bufsize += SH_TOK_BUFSIZE;
			tokens_backup = tokens;
			tokens = realloc(tokens, bufsize * sizeof(char *));
			if (!tokens) {
				free(tokens_backup);
				fprintf(stderr, "sh: allocation error\n");
				exit(EXIT_FAILURE);
			}
		}
		if(flag == 0){
			token = strtok(NULL, SH_TOK_DELIM);
		}
		else if(flag == 1){
			token = strtok(NULL, PIPE_DELIM);
		}
		else if(flag == 2){
			token = strtok(NULL, SEMI_DELIM);
		}
		else if(flag == 3){ //only working for forward slash directories
			token = strtok(NULL, SLASH_DELIM);
		}

	}
	tokens[position] = NULL;
	return tokens;
}

char *sh_read_line(void)
{
	char *line = NULL;
	size_t bufsize = 0;  // have getline allocate a buffer for us

	if (getline(&line, &bufsize, stdin) == -1) {
		if (feof(stdin))  // EOF
		{
			fprintf(stderr, "EOF\n");
			exit(EXIT_SUCCESS);
		} else {
			fprintf(stderr, "Value of errno: %d\n", errno);
			exit(EXIT_FAILURE);
		}
	}
	return line;
}

void strip_str_end(char * s){
	while(strlen(s) > 0 && (s[strlen(s)-1] == ' ' || s[strlen(s)-1] == '\n')){
		s[strlen(s)-1] = '\0';
	}
}

void strip_str_lead_copy(char * str){
	int index;
	int i;

	index = 0;

	while(str[index] == ' ')
	{
		index++;
	}

	if(index != 0)
	{
		i = 0;
		while(str[i + index] != '\0')
		{
			str[i] = str[i + index];
			i++;
		}
		str[i] = '\0'; 
	}
}

int sh_launch(char **args,char * line )
{
	pid_t child_pid; 
	pid_t wait_result;
	int stat_loc;
	char* filename;
	char *clean_args[MAX_TOK];
	int count = 0;
	int out_val = -1;
	int in_val = -1;
	char ** args2 = args;
	int i;
	int pipe_count= 0;
	int semi_flag = 0;
	for(char* c = *args2; c; c=*++args2){
		clean_args[count] = c;
		if(strcmp(c, ">")==0){
			if(DEBUG==1){
				printf("found greater than");
			}
			filename = *++args2;
			if(DEBUG ==1){
				printf("Filename %s\n", filename);
			}
			out_val = count;
			count--;
		}
		else if(strcmp(c, "<")==0){
			if(DEBUG==1){
				printf("found less than");
			}
			filename = *++args2;
			if(DEBUG ==1){
				printf("Filename %s\n", filename);
			}
			in_val = count;
			count--;
		}
		else if(strcmp(c, "|")==0){
			pipe_count++;
		}
		else if(strcmp(c, ";")==0){
			semi_flag = 1;		
		}
		count++;
	} // redirection
	if(semi_flag == 1){
		int semi_count = 0;
		char **semi_args = sh_split_line(line, 2);
		for(char ** semi = semi_args; *semi != NULL; ++semi){
			semi_count++;
			//printf("semi %s\n", *semi);
			pid_t pid;
			pid = fork();
			if(pid == 0){
				char ** s = sh_split_line(*semi,0);
				execvp(s[0], s);
			}
		}
		for(int p = 0; p < semi_count; p++){
			wait_result = waitpid(-1, NULL, WUNTRACED);
			//printf("### Parent SEMI ###\nCurrent PID: %d and Child PID: %d\n", getpid(), wait_result);
		}
	}
	char **pipe_args = sh_split_line(line, 1); // ls -l, wc
	int num_processes = 0;
	for(char ** cpy = pipe_args; *cpy != NULL; ++cpy){
		num_processes++;
	}
	int ** pipes = malloc(sizeof(int *)*(num_processes-1));
	for(int i = 0; i < num_processes-1; i++){
		pipes[i] = malloc(sizeof(int)*2);
		pipe(pipes[i]);
	}
	if(DEBUG ==1){
		printf("line 168 %d\n", num_processes);
	}
	for(int index = 0; index < num_processes; index++){
		strip_str_lead_copy(pipe_args[index]);
		strip_str_end(pipe_args[index]);
		// pipe[index] is the child output pipe, 
		// pipe[index-1] is the child input pipe
		pid_t pid;
		pid = fork();
		if(pid == 0){ // doing child
			int child_index = index;
			//printf("child pipe arg %s %d\n", pipe_args[child_index], child_index);
			//redirect input 
			if(child_index == 0&&in_val!=-1){
				// redirect input from file
				if(DEBUG == 1){
					printf("redirect to file - in %d %sxxx %sxxx\n", child_index, pipe_args[child_index], filename);
				}
				int fd2;
				errno = 0;
				fd2 = open(filename, O_RDONLY);
				dup2(fd2, STDIN_FILENO);
				close(fd2);

			}
			else if(child_index!=0){ 
				// redirect input from child input pipe
				if(DEBUG == 1){
					printf("redirect input %d %s\n", child_index, pipe_args[child_index]);
				}
				dup2(pipes[child_index-1][0],STDIN_FILENO);
				//close(STDIN_FILENO);
			}

			else{
				if(DEBUG == 1){
					printf("else #1  %d %s\n", child_index, pipe_args[child_index]);
				}
				// no redirection

				//close(STDIN_FILENO);
			}


			// redirect output
			if(child_index == num_processes - 1&&out_val!=-1){
				//redirect output to file
				if(DEBUG == 1){
					printf("redirect to file - out %d %s\n", child_index, pipe_args[child_index]);
				}
				int fd1;
				fd1 = open(filename, O_WRONLY | O_TRUNC | O_CREAT, 0700); 
				//		S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
				dup2(fd1, STDOUT_FILENO);
				close(fd1);
			}
			else if(child_index!=num_processes-1){
				//redirect output to child output pipe
				if(DEBUG == 1){
					printf("redirect output %d %s\n", child_index, pipe_args[child_index]);
				}
				close(STDOUT_FILENO);
				dup2(pipes[child_index][1], STDOUT_FILENO);
			}
			else{
				if(DEBUG == 1){
					printf("else #2  %d %s\n", child_index, pipe_args[child_index]);
				}
				//no redirection
				//	close(STDOUT_FILENO);
			}
			for(int i = 0; i < num_processes-1; i++){
				close(pipes[i][0]);
				close(pipes[i][1]);
			}
			char * ltptr = strchr(pipe_args[child_index], '<');
			if(ltptr != NULL){
				*ltptr = '\0';
			}
			char * gtptr = strchr(pipe_args[child_index], '>');
			if(gtptr != NULL){
				*gtptr = '\0';
			}
			if(DEBUG == 1){
				printf("args %s %d\n", pipe_args[child_index], child_index);
			}
			char ** s = sh_split_line(pipe_args[child_index],0);
			if(DEBUG == 1){
				printf("s[0] : %s xxx\n", s[0]);
			}
			errno = 0;
			execvp(s[0], s); 
		} // if child 
		if(DEBUG == 1){
			printf("pipe arg %s %d\n", pipe_args[index], pid);
		}
		//close(STDIN_FILENO);
		//parent code
	}// for loop 
	// this part of the program is for exec of basic cmds and redirect operators
	for(int i = 0; i < num_processes-1;i++){
		//close pipes
		close(pipes[i][0]);
		close(pipes[i][1]);
	}
	for(int i = 0; i < num_processes;i++){
		wait_result = waitpid(-1, NULL, WUNTRACED);
		if(DEBUG == 1){
			printf("### Parent ###\nCurrent PID: %d and Child PID: %d\n", getpid(), wait_result);
		}
	}
	return 0;
}

char * change_dir(char * pathname){
	char cwd[1000];
	char * curr = getcwd(cwd, sizeof(cwd));
	//printf("current dir %s\n", curr);
	chdir(pathname);
	curr = getcwd(cwd, sizeof(cwd));
	return curr;
}

char ** history;
int pos = 0;
int bufsize= SH_TOK_BUFSIZE;
void update_history(char ** history, char * line){
	//need to fix not working with looping shell 
	//history = malloc(10 * sizeof(char *));
	//history = realloc(history, bufsize * sizeof(char *));
	//printf("line %s\n", line);
	char **hist_backup;
	char * input_line = malloc(strlen(line) + 1); 
	strcpy(input_line, line);
	history[pos] = input_line;
	//printf("curr hist value %s\n", history[pos]);
	pos++;
	if (pos >= bufsize) {
		bufsize += SH_TOK_BUFSIZE;
		hist_backup = history;
		history = realloc(history, bufsize * sizeof(char *));
		if (!history) {
			free(hist_backup);
			fprintf(stderr, "sh: allocation error\n");
			exit(EXIT_FAILURE);
		}
	}
}

void print_history(char ** history){
	int i = 0;
	for(char* c = *history; c; c=*++history){
		printf("\t%d  %s\n", i, c); 
		i++;
	}
}
int sh_execute(char **args, char * line)
{
	if (args[0] == NULL) {
		return 1;  // An empty command was entered.
	}
	char ** dirs;
	char * curr_dir;
	int len_args = sizeof(args) / sizeof(char *);
	// cannot pick up & in for loop, for some reason len_args with ls & is len of 1 not 2
	for(int j = 0; j < len_args; j++){
		if(strcmp(args[j], "cd")==0){
			if(args[j+1] != NULL){
				curr_dir = change_dir(args[j+1]);
			}
			else{
				//cd by itself, trying to go to previous directory ( maybe not necessary for project )
				char curr_cwd[1000];
				char * curr = getcwd(curr_cwd, sizeof(curr_cwd));
				dirs = sh_split_line(curr, 3); 
				char * prev_dir = dirs[0]; 
				int len_dirs = sizeof(dirs) / sizeof(char *);
				curr_dir = change_dir(prev_dir);
			}
		}
		else if(strcmp(args[j], "&")==0){
			//printf("i am in bg\n");
		}
		else if(strcmp(args[j], "history")==0){
				
			print_history(history); // added new
		}
	}

	return sh_launch(args, line);   // launch
}

void sh_loop(void)
{
	history = malloc(bufsize * sizeof(char *));
	char *line;
	char **args;
	int status;
	do {
		printf("143A$ ");
		line = sh_read_line();
		char * line1 = malloc(strlen(line) + 1); 
		strcpy(line1, line);
		args = sh_split_line(line, 0);
		update_history(history, line1); //added new
		status = sh_execute(args, line1);
		free(line1);
		free(line);
		free(args);
	} while (status==0);
}

int main(int argc, char **argv)
{
	sh_loop();
	return EXIT_SUCCESS;
}

