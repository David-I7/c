#define _DEFAULT_SOURCE
#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include <wait.h>
#include <unistd.h>
#include <time.h>

volatile int nrP = 0;
volatile int nrC = 0;
pid_t copil;

void c(int n){
    signal(n,c);
    ++nrC;
}

void p(int n){
    signal(n,p);
    ++nrP;
}

void cInt(int n){
    printf("Copilul a primit: %d\n",nrC);
    exit(0);
}


void asteaptaCopil(){
    printf("Parintele a primit: %d\n",nrP);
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

void pInt(int n){
    asteaptaCopil();
}

int main(){
    sigset_t set; sigemptyset(&set);sigaddset(&set,SIGUSR1);sigaddset(&set,SIGINT);
    sigprocmask(SIG_SETMASK,&set,NULL);sigemptyset(&set);

    signal(SIGUSR1,p);signal(SIGINT,pInt);
    srand(time(NULL));

    if(! (copil = fork())){
        signal(SIGUSR1,c);signal(SIGINT,cInt);
        
        int nr = 50;
        printf("Copilul trimite: %d\n",nr);

        while(nr > 0){
            kill(getppid(),SIGUSR1);
            sigsuspend(&set);
            --nr;
        }

        kill(getppid(),SIGINT);
        printf("Copilul a primit: %d\n",nrC);
        exit(0);
    }

    int nr = 100;
    printf("Parintele trimite: %d\n",nr);
    while(nr> 0){
        sigsuspend(&set);
        kill(copil,SIGUSR1);
        --nr;
    }
    kill(copil,SIGINT);
    asteaptaCopil();
}
