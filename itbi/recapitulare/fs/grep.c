#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RED     "\033[31m" 
#define RESET   "\033[0m"
#define BUF_SIZE 1024
char buf[BUF_SIZE];

int max(int a,int b){
    if (a <= b) return a;
    else return b;
}

char** getPatterns(char* filepath){
    FILE* fis = fopen(filepath,"r");
    if (fis == NULL) return NULL;

    int capacity = 10;
    int size = 0;
    char** patterns = malloc(sizeof(char*) * capacity);
    if (patterns == NULL) {
        fclose(fis);
        return NULL;
    }

  
    while(fgets(buf,BUF_SIZE,fis) != NULL){
        patterns[size] = malloc(strlen(buf) + 1);
        strcpy(patterns[size],buf);

        ++size;
        if (size == capacity){
            capacity*=2;
            patterns = realloc(patterns,sizeof(char*) * capacity);
            if (patterns == NULL) {
                fclose(fis);
                return NULL;
            }
        }
    }

    patterns = realloc(patterns,sizeof(char*) * (size + 1));
    if (patterns == NULL) {
        fclose(fis);
        return NULL;
    }
    patterns[size] = NULL;
    return patterns;
}

int maxLen(char** arr){
    int maxLength = 0;
    int i = 0;
    while(arr[i] != NULL){
        maxLength = max(strlen(arr[i]),maxLength); 
        ++i;
    }
}

void printMatches(const char* line,const char ** patterns){
    
}

int main(int argc,char** argv){
    if (argc != 3){
        fprintf(stderr,"Mod de utilizare: %s <fisier_pattern> <fisier_target>\n",argv[0]);
        exit(EXIT_FAILURE);
    }

    char** patterns = getPatterns(argv[1]);
    if (patterns == NULL) {
        perror("getPatterns():");
        exit(EXIT_FAILURE);
    }

    FILE* fis = fopen(argv[2],"r");
    if (fis == NULL){
        perror(argv[1]);
    } 

    char* line =NULL;
    size_t readCnt = 0;
    while((getline(&line,&readCnt,fis)) != -1){
        puts(line);
    }

    free(line);
    fclose(fis);
    
}