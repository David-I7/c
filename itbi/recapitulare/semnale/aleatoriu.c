#define _DEFAULT_SOURCE
#include <signal.h>
#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <wait.h>

int sig[_NSIG / 2];
void h(int n){
    signal(n,h);
    ++sig[n];
}
void g(int n){
    signal(n,g);
}
void k(int n){
    int status;
    wait(&status);

    if (WIFEXITED(status)){
        printf("Exit status: %d\n",WEXITSTATUS(status));
    }else{
        printf("No exit\n");
    }

    puts("Semnale primite:");
    int total = 0;
    for(int i=0; i <_NSIG /2;++i){
        printf("%d ",sig[i]);
        total+=sig[i];
    }
    printf("\nTotal primite: %d\n",total);
    exit(0);
}
int main(){
    sigset_t set;sigemptyset(&set);sigaddset(&set,SIGUSR1);sigaddset(&set,SIGCHLD);
    sigprocmask(SIG_SETMASK,&set,NULL);
    sigemptyset(&set);
    pid_t pid;

    for (int sig = 1; sig < _NSIG / 2; ++sig){
        if(sig == SIGKILL || sig == SIGCONT || sig == SIGSTOP || sig == SIGCHLD) continue;
        signal(sig,h);
    }
    signal(SIGCHLD,k);


    if( ! (pid = fork())){
        signal(SIGUSR1,g);
        srand(time(NULL));
        int cnt = rand() % 20;
        printf("Nr trimise: %d\n",cnt);
        for(int i = 0 ; i< cnt; ++i){
            int sig=SIGKILL;
            while(sig == 0 || sig == SIGKILL || sig == SIGCONT || sig == SIGSTOP || sig == SIGCHLD ){
                sig = rand() % (_NSIG / 2);
            }
            
            kill(getppid(),sig);
            sigsuspend(&set);
        }

        exit(10);
    }

    while(1){
       sigsuspend(&set); 
       kill(pid,SIGUSR1); 
    }

}
