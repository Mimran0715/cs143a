#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>


int main(int argc, char * argv[]){
        char * a;
        int i;
        int pipe_flag = 0;
        int num_cmds = 0;
        for(i = 0; i < argc; i++){
             if(strcmp(argv[i], "|") == 0){
                  pipe_flag = 1;
             }
             else{
                  num_cmds++;
             }
        }
        
        int fd[2];
        pipe(fd);
        pid_t pid;
        int j;
        pid = fork();
        for(j = 1; j < argc-1; j++){
             if(strcmp(argv[j], "|") != 0){
             if(pid == 0){
               char * s[] = {argv[j], NULL};
               close(fd[0]);
               dup2(fd[1], 1);
               //close(fd[0]);
               execvp(s[0], s);
             }
 
            } //strcmp if
        } // for loop 
        
            wait(NULL);
            char * s[] = {argv[argc-1], NULL};
            close(fd[1]);
            dup2(fd[0], 0);
            //close(fd[1]);
            //printf("in parent, before exec\n"); 
            execvp(s[0], s);
            //wait(NULL);
       
            return 0;
}


	/*int arr[] = {1, 2, 3, 4, 1, 2};
        int arrSize = sizeof(arr) / sizeof(int);
        int start, end;
        int fd[2];
        if(pipe(fd) == -1){
	     return 1;
        }
        int id = fork();
        if(id == -1){
             return 2;
        }
        if(id == 0){
             start = 0;
             end = start + arrSize/2;
        }
        else{
	     start = arrSize / 2;
             end = arrSize;
	}
        int sum = 0;
        int i;
        for(i = start; i < end; i++){
	     sum += arr[i];
        }*/

