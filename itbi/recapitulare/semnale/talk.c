#define _DEFAULT_SOURCE

// Problema nr. 25 din Procese, semnale, tuburi
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

// buffer pentru citirea unei linii de la stdin
#define BUF_SIZE 4
char buf[BUF_SIZE];

// ID-ul procesului destinatar
pid_t pid;

// pozitia in c
volatile int pos = 0;
// caracterul trimis
volatile char c = 0;

// Procesul trimite semnalul SIGUSR1 daca bitul curent din descopunerea
// caracterului in baza 2 este 0, altfel trimite SIGUSR2.
// Pentru fiecare bit trimis, asteapta confirmare de la procesul destinatar.
// Cu implementarea aceasta, pot trimite orice caracter ascii nu numai cele
// 28 precizate in enunt.

void s1(int n){
    // s1 = bitul 0
    ++pos;
    if (pos == 8){
        write(STDOUT_FILENO,(void *)&c,sizeof(char));
        pos = 0;
        c = 0;
    }
    // semnalul de confirmare 
    kill(pid,SIGALRM);
}

void s2(int n){
    // s2 = bitul 1
    c = c | (1 << pos);
    ++pos;
    if (pos == 8){
        write(STDOUT_FILENO,(void *)&c,sizeof(char));
        pos = 0;
        c = 0;
    }
    // semnalul de confirmare
    kill(pid,SIGALRM);
}

void a(int n){};

// descompunerea in baza 2 a caracterului (unsigned)
int descompunere[8];
void descompune(char c){
    int i = 0;
    while(c > 0){
        if (c%2 == 1){
            descompunere[i]= 1;
        }else descompunere[i] = 0;
        ++i;
        c/=2;
    }
    for(;i<8;++i){
        descompunere[i] = 0;
    }
}

int trimiteCaracter(char c,const sigset_t* set){
    descompune(c);

    for (int i = 0; i < 8;++i){
        if (descompunere[i]){
            kill(pid,SIGUSR2);
        }else kill(pid,SIGUSR1);

        // astept confirmare pentru bitul trimis
        sigsuspend(set);
    }
}

int main(){
    struct sigaction action = {0};
    action.sa_handler = a;

    // activez SA_RESTART pentru ca procesul destinatar este blocat in read (fgets)
    // si vrem sa se restarteze acest apel sistem
    action.sa_flags = SA_RESTART;

    sigaction(SIGALRM,&action,NULL);
    action.sa_handler = s1;
    sigaction(SIGUSR1,&action,NULL);
    action.sa_handler = s2;
    sigaction(SIGUSR2,&action,NULL);

    sigset_t set; sigemptyset(&set);
    sigaddset(&set,SIGALRM);
    sigprocmask(SIG_SETMASK,&set,NULL);
    sigemptyset(&set);

    printf("ID proces curent: %d\n",getpid());
    printf("Introdu id-ul procesului destinatar: ");
    scanf("%d\n",&pid);
    
    while(1){
        fgets(buf,BUF_SIZE ,stdin);
        int i = 0;
        while (buf[i] != '\n' && buf[i] != '\0'){
            trimiteCaracter(buf[i],&set);
            i++;
        }

        // daca linia tastata la stdin este mai mare ca BUF_SIZE, atunci 
        // buf[i] != '\n' si citim in continuare
        if (buf[i] == '\n') trimiteCaracter('\n',&set);
    }

    exit(EXIT_SUCCESS);
}
