#include <stdio.h>
#include <sys/stat.h>
#include <wait.h>
#include <sys/mman.h>
#include <unistd.h>

#define PAGESIZE 4096

int v = 5;

int main(){
  int* shared_mem = mmap(NULL, PAGESIZE, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);

  *shared_mem = 34;
  if(fork() == 0){
    *shared_mem = 42;
    printf("Child process: shared_mem = %d\n", *shared_mem);
    return 0;
  }else{
    wait(NULL);
    printf("Parent process: shared_mem = %d\n", *shared_mem);
  }
}