#define _DEFAULT_SOURCE
#include <stdlib.h>
#include <stdio.h>
#include <dirent.h>
#include <sys/stat.h>
#include <wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

int main(int argc, char** argv){
    if (argc != 3){
        fprintf(stderr,"Mod de utilizare: %s <director> <fisier>\n",argv[0]);
        exit(EXIT_FAILURE);
    }

    DIR* dir = opendir(argv[1]);
    if (dir == NULL){
        perror(argv[1]);
        exit(EXIT_FAILURE);
    }
    char cale[256] ={'\0'};
    int dirLen = strlen(argv[1]);
    strcat(cale,argv[1]);


    struct dirent* dirent;
    struct stat st;
    while((dirent = readdir(dir)) != NULL){
        if (strcmp(dirent->d_name,".") == 0 || strcmp(dirent->d_name,"..") == 0) continue;

        cale[dirLen] = '\0';
        strcat(cale,dirent->d_name);

        if (lstat(cale,&st) != 0){
             perror(cale);continue;
        }

        if(S_ISREG(st.st_mode)){
            if ((st.st_mode & (S_IXUSR | S_IXGRP | S_IXOTH)) == 0)
    continue;

            if (chmod(cale,st.st_mode | S_IXUSR) !=0){
                perror(cale);continue;
            };

            if (!fork()){
                int d1 = open(argv[2],O_WRONLY | O_APPEND | O_CREAT,S_IRUSR | S_IWUSR);
                if(d1 == -1){
                    perror(argv[2]);
                    exit(EXIT_FAILURE);
                }

                dup2(d1,STDOUT_FILENO);
                close(d1);
                execl(cale,cale,NULL);
                exit(EXIT_FAILURE);
            }
        }
    }
    
    closedir(dir);
    while(wait(NULL) > 0);
    exit(EXIT_SUCCESS);
}