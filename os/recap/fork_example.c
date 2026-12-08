#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void helloWoild(){
  int pid = fork();
  if (pid == 0){
    printf("Hello from child with ppid=%d and pid=%d\n",getppid(),getpid());
    exit(EXIT_SUCCESS);
  }else{
    printf("Hello from parent with pid=%d and childId=%d\n",getpid(),pid);
  }
}

void complexExample(){
  int k = 3;
  int i = 0;
  int initialProcess = getpid();
  while(fork()){
    i++;
    if (i == k) break;
  }
  
  printf("%d\n",k);
  if(initialProcess != getpid()){
    exit(0);
  }
}
                             
int main(){
  helloWoild();
  complexExample();
}

