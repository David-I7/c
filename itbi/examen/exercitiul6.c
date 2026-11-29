#define _DEFAULT_SOURCE

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <wait.h>

volatile int nrPare = 0;
volatile int nrImpare = 0;

void s1(int n){
    signal(n,s1);
    ++nrImpare;
}
void s2(int n){
    signal(n,s2);
    ++nrPare;
}
void confirmare(int n){
    signal(n,confirmare);
}

int main(){

    int pipefds[2][2];
    for(int i = 0 ; i < 2;++i){
        if (pipe(pipefds[i]) == -1){
            perror("pipe()");
            exit(EXIT_FAILURE);
        }
    }

    signal(SIGUSR1,s1);signal(SIGUSR2,s2);
    sigset_t set;sigemptyset(&set);sigaddset(&set,SIGUSR1);sigaddset(&set,SIGUSR2);
    sigprocmask(SIG_SETMASK,&set,NULL);
    sigemptyset(&set);

    pid_t pid[2];
    for(int i = 0; i < 2;++i){
        if (! (pid[i] = fork())){
            if (i == 0){
                close(pipefds[0][1]);close(pipefds[1][0]);close(pipefds[1][1]);
                dup2(pipefds[0][0],STDIN_FILENO);close(pipefds[0][0]);
                signal(SIGUSR1,confirmare);

                int n;
                while(read(STDIN_FILENO,&n,sizeof(int)) > 0){
                    sigsuspend(&set);
                    if (n % 2 == 1){
                        kill(getppid(),SIGUSR1);
                    }
                }

                exit(0);
            }else{
                close(pipefds[0][0]);close(pipefds[0][1]);close(pipefds[1][1]);
                dup2(pipefds[1][0],STDIN_FILENO);close(pipefds[1][0]);
                signal(SIGUSR2,confirmare);

                int n;
                while(read(STDIN_FILENO,&n,sizeof(int)) > 0){
                    sigsuspend(&set);
                    if (n % 2 == 0){
                        kill(getppid(),SIGUSR2);
                    }
                }
                exit(0);
            }
        }
    }

    close(pipefds[0][0]);close(pipefds[1][0]);
    int n;
    while(scanf("%d",&n) > 0){
        write(pipefds[0][1],&n,sizeof(int));
        write(pipefds[1][1],&n,sizeof(int));
        // masca este blocata, deci nu pierdem semnale pentru ca primul ramane in pending!!
        kill(pid[0],SIGUSR1);       
        kill(pid[1],SIGUSR2);

        sigsuspend(&set);
    }

    close(pipefds[0][1]);close(pipefds[1][1]);
    while(wait(NULL) != -1);

    printf("SIGUSR1: %d\n",nrImpare);
    printf("SIGUSR2: %d\n",nrPare);
}