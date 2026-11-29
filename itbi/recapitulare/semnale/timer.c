#define _DEFAULT_SOURCE
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/types.h>
#include <unistd.h>
#include <wait.h>

volatile time_t start;
void h(int n){
    signal(n,h);
    printf("Semnal: %d\nSecunde: %f\n\n",n,difftime(time(NULL),start));
}

void g(int n){
    wait(NULL);
    exit(0);
}

void k (int n){
    signal(n,k);
}

int main(){
    start = time(NULL);

    for( int i = 1; i < _NSIG /2; ++i ){
        if (i == SIGKILL || i == SIGCONT || i == SIGSTOP) continue;
        signal(i,h);
    }
    signal(SIGTERM,g);
    sigset_t set;sigemptyset(&set);sigaddset(&set,SIGUSR1);
    sigprocmask(SIG_SETMASK,&set,NULL);sigemptyset(&set);
    pid_t copil;

    if(! (copil = fork())){
        srand(time(NULL));
        signal(SIGUSR1,k);
        int cnt = rand() % 20;
        for(int i = 0; i < cnt;++i){
            int sig = 0;
            while(sig == 0 || sig == SIGKILL || sig == SIGCONT || sig == SIGSTOP || sig == SIGTERM){
                sig = rand() & ((_NSIG-2) / 2);
            }
            kill(getppid(),sig);
            sigsuspend(&set);
            sleep(rand() % 3);
        }

        kill(getppid(),SIGTERM);
        exit(0);
    }

    while(1){
        sigsuspend(&set);
        kill(copil,SIGUSR1);
    }
}