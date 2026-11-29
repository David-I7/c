#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>
#include <dirent.h>

#define BUF_SIZE 1024
char path[BUF_SIZE];

int max(int a, int b){
    return a>= b ? a : b;
}

typedef struct String{
    char* data;
    int size;
    int capacity
}String;

String* createString(int capacity){
    String* s = malloc(sizeof(String));
    if (s == NULL) return NULL;
    s->data = malloc(sizeof(char) * capacity);
    if (s->data == NULL) {
        free(s);
        return NULL;
    }
    s->size = 0;
    s->capacity = 0;
}

void freeString(String* s){
    free(s->data);
    free(s);
}

int appendString(String* s,char* t){
    int lenT = strlen(t);
    if (s->size + lenT >= s->capacity){
        s->capacity= max(s->size + lenT + 1, s->capacity * 2);
        char* newData = realloc(s->data,s->capacity);
        if (newData == NULL) return -1;
        s->data = newData;
    }

    strcat(s->data + s->size,t);
    s->size+=lenT;
    return 0;
}

int resizeString(String* s, int capacity){
    if (capacity == s->capacity) return 0;
    
    char* newData = realloc(s->data,capacity);
    if (newData == NULL) return -1;
    s->capacity = capacity;
    s->data = newData;
}


void appendPath(String* path,char*filename){
    if (path->size == 0 || path->data[path->size - 1] == '/'){
        appendString(path,filename);
    }else{
        appendString(path,"/");
        appendString(path,filename);
    } 
}

size_t traverseDir(char* path){
    DIR* dir = opendir(path);
    if (dir == NULL){
        perror(path);
        return 0;
    }

    size_t total = 0;
    struct dirent* entry;
    struct stat st;
    size_t oldLen = strlen(path);
    while((entry = readdir(dir)) != NULL){
        if (strcmp(".",entry->d_name) == 0 || strcmp("..",entry->d_name) == 0) continue;

        appendPath(path,entry->d_name);
        lstat(path,&st);

        if (S_ISREG(st.st_mode) || S_ISLNK(st.st_mode)){
            total += st.st_size;
        }else if (S_ISDIR(st.st_mode)){
            total += traverseDir(path);
        }

        path[oldLen] = '\0';
    }

    closedir(dir);
    return total;
}

int main(int argc,char** argv){
    if (argc != 2){
        fprintf(stderr,"Mod de utilizare: %s <fis>",argv[0]);
        exit(EXIT_FAILURE);
    }

    struct stat st;
    if (lstat(argv[1],&st) == -1){
        perror(argv[1]);
        exit(EXIT_FAILURE);
    };

    if(S_ISREG(st.st_mode)){
        printf("%ld\n",st.st_size);
    }else if (S_ISDIR(st.st_mode))
    {
        appendPath(path,argv[1]);
        printf("%ld\n",traverseDir(path));
    }

    exit(EXIT_SUCCESS);
}