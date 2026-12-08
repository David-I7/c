#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>

void handler(int sig){
  signal(SIGINT, handler);
  char* message = "Signal received: ";
  write(1, message, sizeof(char) * strlen(message));
  write(1, &sig, sizeof(int));
  write(1, "\n", 1);
}

int main(){
  sigset_t set;
  sigemptyset(&set);
  sigaddset(&set, SIGINT);
  sigprocmask(SIG_SETMASK, &set, NULL);
  sigemptyset(&set);

  signal(SIGINT, handler);

  printf("[ppid: %d]\n", getpid());
  pid_t pid = fork();
  if(pid == 0){
    while(1){
      sigsuspend(&set);
      printf("Signal handled by child\n");
      sleep(2);
      kill(getppid(), SIGINT);
      printf("Signal sent to parent\n");
    }
  }else{
    printf("[childId: %d]\n", pid);
    while(1){
      sleep(2);
      kill(pid, SIGINT);
      printf("Signal sent to child\n");
      sigsuspend(&set);
      printf("Signal handled by parent\n");
    }
  }
  
  return 0;
}