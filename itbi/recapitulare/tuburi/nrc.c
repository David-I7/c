#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>

#define BUF_SIZE 1024
char buf[BUF_SIZE];

int main(int argc, char** argv){
    if (argc < 2){
        fprintf(stderr,"Mod de utilizare: %s <prog> [arg]...\n",argv[0]);
        exit(EXIT_FAILURE);
    }

    int pipes[2];
    if (pipe(pipes) == -1){
        perror("pipe()");
        exit(EXIT_FAILURE);
    }

    dup2(pipes[0],STDIN_FILENO);close(pipes[0]);

    if (! fork()){
        close(STDIN_FILENO);
        dup2(pipes[1],STDOUT_FILENO);close(pipes[1]);

        char * cur = argv[1];
        int i = 0;
        while (cur != NULL)
        {
            argv[i] = argv[i+1];
            cur = argv[i+1];
            ++i;
        }
        
        execvp(argv[0],argv);
        perror("exec()");
        exit(EXIT_FAILURE);
    }

    close(pipes[1]);
    size_t totalCuv = 0;
    size_t readCnt = 0;
    int inWord= 0;
    while((readCnt = read(STDIN_FILENO,buf,BUF_SIZE)) > 0){
        size_t i =0;
        while(i < readCnt){
            if (inWord){
                if(isspace(buf[i])){
                    ++totalCuv;
                    inWord = 0;
                }
            }else{
                if (!isspace(buf[i])){
                    inWord = 1;
                }
            }
            ++i;
        }
    }
    if (inWord) ++totalCuv;

    printf("Total cuvinte: %ld\n",totalCuv);
    exit(EXIT_SUCCESS);
}