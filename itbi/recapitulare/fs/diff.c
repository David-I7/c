#define _DEFAULT_SOURCE
#include <stdlib.h>
#include <stdio.h>
#include <dirent.h>
#include "../../dts/vector.h"
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>

#define BUF_SIZE 1024
char buf[BUF_SIZE];
char buf2[BUF_SIZE];
char dirPath[1024];
char dirPath2[1024];
char fileTypes[][13] = {"regular file","directory","other file"};

typedef struct FileInfo{
    unsigned long int iNode;
    char* fileName;
}FileInfo;

Vector* readDir(DIR* dir){
    Vector* v = vectorCreate();
    struct dirent* dirent;
    while((dirent = readdir(dir)) != NULL){
        if (strcmp(dirent->d_name,".") == 0 || strcmp(dirent->d_name,"..") == 0) continue;

        FileInfo* file = malloc(sizeof(FileInfo));
        file->iNode = dirent->d_ino;
        file->fileName = malloc(sizeof(char) * (strlen(dirent->d_name) + 1));
        strcpy(file->fileName,dirent->d_name);
        vectorPushback(v,file);
    }

    return v;
}

void freeFileInfo(FileInfo* info){
    free(info->fileName);
}

void freeVector(Vector* v){
    for(int i =0 ;i < v->size;++i){
        FileInfo* info = v->buf[0];
        freeFileInfo(info);
    }
    vectorFree(v);
}

void appendPath(char* path,char*filename){
    int len = strlen(path);
    if (len == 0 || path[len -1] == '/'){
        strcat(path + len,filename);
    }else{
        path[len] = '/';
        strcat(path+len+1,filename);
    } 
}

int getFileType(mode_t mode){
    if (S_ISREG(mode)){
        return 0;
    }else if(S_ISDIR(mode)){
        return 1;
    }else{
        return 2;
    }
}

int compareFiles(char* path,char* path2){
    FILE* f1,*f2 ;
    if ((f1 = fopen(path,"r")) == NULL || (f2 = fopen(path2,"r")) == NULL){
        perror("fopen()");
        return -1;
    }

    int readCnt;
    while(1){
        readCnt = fread(buf,sizeof(char),BUF_SIZE -1,f1);
        fread(buf2,sizeof(char),BUF_SIZE-1,f2);

        buf[readCnt] = '\0';
        buf2[readCnt] = '\0';

        if (readCnt == 0) break;

        if (strcmp(buf,buf2) != 0){
            return -1;
        }
    }

    fclose(f1);
    fclose(f2);
    return 0;
}

void popVector(Vector* v, FileInfo* record,int i){
    if (v->size == 1){
        freeFileInfo(record);
        vectorPopback(v);
    }else{
        vectorSwap(v,i,v->size -1);
        freeFileInfo(record);
        vectorPopback(v);
    }
}

void compareDirs(char* dirname,char* dirname2){
    DIR* dir = opendir(dirname);
    if (dir == NULL){
        perror(dirname);
        return;
    }
    DIR* dir2 = opendir(dirname2);
    if (dir2 == NULL){
        perror(dirname2);
        return;
    }

    Vector* v = readDir(dir);

    struct dirent* dirent;
    while((dirent = readdir(dir2)) != NULL){
        if (strcmp(dirent->d_name,".") == 0 || strcmp(dirent->d_name,"..") == 0) continue;
        
        int handled = 0; 

        for(int i = 0; i < v->size;++i){
            FileInfo* record = v->buf[i];
            if(record->iNode == dirent->d_ino){
                popVector(v,record,i);
                handled = 1;
                break;
            }
            else if (strcmp(record->fileName,dirent->d_name) != 0) continue;
            
            // names are equal; inodes are not => check differences
            int fileLen = strlen(record->fileName);
            int fileLen2 = strlen(dirent->d_name);
            appendPath(dirPath,record->fileName);
            appendPath(dirPath2,dirent->d_name);
            struct stat st;
            struct stat st2;

            int error = 0;
            if (lstat(dirPath,&st) == -1 || lstat(dirPath2,&st2) == -1){
                perror("lstat()");
                error= 1;
            }

            if (!error){
                int type = getFileType(st.st_mode),type2= getFileType(st2.st_mode);

                if (type != type2){
                    printf("File %s is a %s while file %s is a %s\n",dirPath,fileTypes[type],dirPath2,fileTypes[type2]);    
                }else{
                    if (type == 0){
                         if (compareFiles(dirPath,dirPath2) != 0){
                                printf("File %s is not equal to file %s\n",dirPath,dirPath2);
                        }
                    }else if (type == 1){
                        compareDirs(dirPath,dirPath2);
                    }else{
                        printf("Files have not been checked!\n");
                    }
                }
                popVector(v,record,i);
                handled =1;
            }

            // restore state
            dirPath[strlen(dirPath) - fileLen] = '\0';
            dirPath2[strlen(dirPath2) - fileLen2] = '\0';
        }

        if (handled == 0){
            printf("Only in %s: %s\n",dirPath2,dirent->d_name);
        }
    }

    for(int i = v->size-1 ; i>=0;--i){
        FileInfo* record = v->buf[i];
        printf("Only in %s: %s\n",dirPath,record->fileName);
        freeFileInfo(record);
    }
    vectorFree(v);
    closedir(dir);
    closedir(dir2);
}

int main(int argc,char** argv){
    if (argc != 3){
        fprintf(stderr,"Mod de utilizare: %s <dir> <dir2>\n",argv[0]);
        exit(EXIT_FAILURE);
    }

    strcat(dirPath,argv[1]);
    strcat(dirPath2,argv[2]);

    compareDirs(dirPath,dirPath2);
}