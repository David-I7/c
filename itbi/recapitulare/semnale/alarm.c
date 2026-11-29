#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>
#include <wait.h>

volatile int nr = 0;
pid_t copil;
void h(int n){
    signal(n,h);
    ++nr;
}

void i(int n){
    signal(n,i);
}

void a(int n){
    printf("Total semnale primite: %d\n",nr);
    kill(copil,SIGKILL);
    int status;

    wait(&status);

    if (WIFEXITED(status)){
        status = WEXITSTATUS(status);
        printf("Exit code copil: %d\n",status);
    }else if(WIFSIGNALED(status)){
        printf("Copilul a fost terminat de semnalul: %d\n",WTERMSIG(status));
    }else{
        printf("IDK \n");
    }

    exit(0);
}

int main(){
    struct itimerval itimerval = {
        .it_interval = {
            .tv_sec =0,
            .tv_usec = 0
        },
        .it_value = {
            .tv_sec = 4,
            .tv_usec = 0
        }
    };

    sigset_t set; sigemptyset(&set);sigaddset(&set,SIGUSR1);sigaddset(&set,SIGALRM);
    sigprocmask(SIG_SETMASK,&set,NULL);sigemptyset(&set);
    signal(SIGUSR1,h);
    signal(SIGALRM,a);
    setitimer(ITIMER_REAL,&itimerval,NULL);

    if (! (copil = fork())){
        signal(SIGUSR1,i);

        int i=100;
        while(i> 0){
            kill(getppid(),SIGUSR1);
            --i;
            sigsuspend(&set);
        }
        while(1){};
    }

    while(1){
        sigsuspend(&set);
        kill(copil,SIGUSR1);
    }
}