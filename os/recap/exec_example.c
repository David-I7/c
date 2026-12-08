#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(){
   int pid = fork();
   if(pid == 0){
      execlp("ls", "ls", "-la", ".",NULL);
      // Will never reach this line
      exit(EXIT_SUCCESS);
   }
  waitpid(pid,NULL,0); 
  printf("ls child exited\n");

  pid = fork();
  if(pid == 0){
    char* arr[] = {"cat","main.c",NULL};
    execv("/bin/cat",arr);
  }
  waitpid(pid,NULL,0); 
  printf("\ncat child exited\n");
}