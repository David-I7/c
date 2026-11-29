// Problema nr. 7 din Procese, semnale, tuburi

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

// Scrie pe stdout
// Daca depth = 1 => atunci scrie pe terminal
// Daca depth > 1 => atunci scrie in tubul pe care l-a inlocuit parintle cu stdout
void writeOutput(int *x, int depth){
     if (depth == 1){
        printf("%d ",*x);
    }else{
        write(STDOUT_FILENO,x,sizeof(int));
    }
}

int mergeSortMultiProcess(int* arr, int n,int depth){
    if (n == 1){
        writeOutput(&arr[0],depth);
        return 0;
    }

    int pipefds[4][2];
    for(int i = 0; i < 4; ++i)
    {
        if(pipe(pipefds[i]) == -1){
            // Eroare la functia pipe()

            // Inchidem tuburile deja deschise
            for (int j = 0; j < i; ++j) {
                close(pipefds[j][0]);
                close(pipefds[j][1]);
            }

            return -1;             
        };
    }


    for(int i = 0; i < 4; ++i){
        if (!fork()){
            if (i == 0){
                // COPIL 1

                close(pipefds[0][0]);close(pipefds[1][0]);close(pipefds[2][0]);
                close(pipefds[2][1]);close(pipefds[3][0]);close(pipefds[3][1]);

                // elemente pare
                int j = 0;
                while(j < n){
                    write(pipefds[0][1],&arr[j],sizeof(int));
                    j+=2;
                }
                close(pipefds[0][1]);

                // elemente impare
                j = 1;
                while(j < n){
                    write(pipefds[1][1],&arr[j],sizeof(int));
                    j+=2;
                }
                close(pipefds[1][1]);
                _exit(0);
            }else if (i == 1){
                // COPIL 2

                close(pipefds[0][0]);close(pipefds[0][1]);close(pipefds[1][0]);
                close(pipefds[1][1]);close(pipefds[2][1]);close(pipefds[3][1]);

                // Algoritmul de interclasare
                int l=0,r=0,readLeft=1,readRight=1, lEOF = 0, rEOF = 0;
                while(1){
                    if (readLeft){
                        lEOF = read(pipefds[2][0],&l,sizeof(int));readLeft=0;
                    }
                    if (readRight)
                        rEOF = read(pipefds[3][0],&r,sizeof(int));readRight=0;
                    
                    if (lEOF == -1 || rEOF == -1) break;

                    if (lEOF == 0){
                        writeOutput(&r,depth);
                        break;
                    }else if (rEOF == 0){
                        writeOutput(&l,depth);
                        break;
                    }else{
                        if (l < r){
                            writeOutput(&l,depth);
                            readLeft = 1;
                        }else{
                            writeOutput(&r,depth);
                            readRight = 1;
                        }
                    }
                }

                while((lEOF = read(pipefds[2][0],&l,sizeof(int))) != 0){
                    writeOutput(&l,depth);
                }
                while((rEOF = read(pipefds[3][0],&r,sizeof(int))) != 0){
                    writeOutput(&r,depth);
                }
                close(pipefds[3][0]);close(pipefds[2][0]);
                fflush(stdout);
                _exit(0);

            }else if (i==2){
                // COPIL 3

                close(pipefds[0][1]);close(pipefds[1][0]);close(pipefds[1][1]);
                close(pipefds[2][0]);close(pipefds[3][0]);close(pipefds[3][1]);
                // schimbam stdout
                dup2(pipefds[2][1],STDOUT_FILENO);close(pipefds[2][1]);
                // schimbam stdin doar pentru depth == 1 
                // pentru ca pentru depth > 1, pipefd[0][0] este deja stdin pentru ca pipe()
                // alege cel mai mic fd valabil la momentul crearii tuburilor
                if (depth == 1){
                    dup2(pipefds[0][0],STDIN_FILENO);
                    close(pipefds[0][0]);
                }
                int size;
                if (n % 2 == 1) size = ((n >> 1) + 1);
                else size = n >> 1;

                int arr[size];
                int i,j=0;
                while(read(STDIN_FILENO,&i,sizeof(int)) > 0){
                    arr[j++]=i;
                }
                // inchidem tubul => fd 0 nu mai exista in tabela de descriptori pentru copii!
                close(STDIN_FILENO);

                if (mergeSortMultiProcess(arr,size,depth + 1) != 0){
                    close(STDOUT_FILENO);
                    _exit(1);
                };
                
                close(STDOUT_FILENO);
                _exit(0);
            }else{
                // COPIL 4

                close(pipefds[0][0]);close(pipefds[0][1]);close(pipefds[1][1]);
                close(pipefds[2][0]);close(pipefds[2][1]);close(pipefds[3][0]);
                // schimbam stdout
                dup2(pipefds[3][1],STDOUT_FILENO);close(pipefds[3][1]);
                // schimbam stdin
                dup2(pipefds[1][0],STDIN_FILENO);close(pipefds[1][0]);
                
                int size= n >> 1;
                
                int i,j=0;
                while(read(STDIN_FILENO,&i,sizeof(int)) > 0){
                    arr[j++]=i;
                }
                // inchidem tubul => fd 0 nu mai exista in tabela de descriptori pentru copii!
                close(STDIN_FILENO);

                if (mergeSortMultiProcess(arr,size,depth + 1) != 0){
                    close(STDOUT_FILENO);
                    _exit(1);
                };
                
                close(STDOUT_FILENO);
                _exit(0);
            }
        }
    }

    // Parintele inchide toate tuburile si asteapta terminarea copiilor  
    for(int i = 0 ; i <4; ++i) {
        close(pipefds[i][0]);
        close(pipefds[i][1]);
    }
    
    int status;
    int error = 0;

    while (1) {
        pid_t w = wait(&status);
        if (w == -1) {
            if (errno == ECHILD)
                break;  // toti copii au fost asteptati
            else {
                error = 1;
                break; // eroare wait()
            }
        }

        if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
            // copilul nu a terminat cu sucess
            error = 1;
        }
    }

    if (error)
        return -1;

    return 0;
}

int main(){
    int arr[1000];
    int i=0;

    while (i < (int)(sizeof(arr)/sizeof(arr[0])) && scanf("%d", &arr[i]) == 1) {
        ++i;
    }

    if (i == 0) exit(EXIT_SUCCESS);

    if (mergeSortMultiProcess(arr,i,1) == -1){
        puts("Eroare pipe()");
        exit(EXIT_FAILURE);
    };

    printf("\n");
    exit(EXIT_SUCCESS);
}

