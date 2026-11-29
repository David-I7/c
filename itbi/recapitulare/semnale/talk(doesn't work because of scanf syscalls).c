#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

int LITERE[] = {
    SIGHUP,
    SIGINT,
    SIGQUIT,
    SIGILL,
    SIGTRAP,
    SIGABRT,
    SIGBUS,
    SIGFPE,
    SIGUSR1,
    SIGSEGV,
     SIGUSR2,
     SIGPIPE,
     SIGALRM,
     SIGTERM,
     SIGSTKFLT,
     SIGCHLD,
     SIGTSTP,
     SIGTTIN,
     SIGTTOU,
     SIGURG,
     SIGXCPU,
     SIGXFSZ,
     SIGVTALRM,
     SIGPROF,
     SIGWINCH,
     SIGIO,
     SIGPWR,
     SIGSYS  
    };

#define BUF_SIZE 1024
char buf[BUF_SIZE];

pid_t pid;
volatile int confirm = 0; 
void h(int n){
    if (confirm){
        // confirmam semnalul
        return;
    }
    char c;
    for(int i = 0; i < 28;++i){
        if (LITERE[i] == n){
            if (i <26){
                c = 'a' + i;
            }else if (i== 26){
                c = ' ';
            }else{
                c = '\n';
            }
            break;
        }
    }
    write(1, &c, 1);
    kill(pid,SIGUSR1);
}


int main(){
    printf("ID proces: %d\n",getpid());
    printf("Introdu id-ul procesului: ");
    scanf("%d",&pid);
    struct sigaction action = {
        .sa_handler = h,
        .sa_flags = SA_RESTART
    };
    for(int i = 0; i < 28;++i){
        sigaction(LITERE[i],&action,NULL);
    }

    sigset_t set; sigemptyset(&set);
    while(1){
        fgets(buf,BUF_SIZE,stdin);
        confirm = 1;
        int i = 0;
        int offset;
        while (buf[i] != '\n'){
            offset =  buf[i] - 'a';

            if (offset < 0){
                kill(pid,LITERE[26]);
            }else  kill(pid,LITERE[offset]);

            sigsuspend(&set);
            i++;
        }
        kill(pid,LITERE[27]);
        sigsuspend(&set);
        confirm = 0;
    }
}
