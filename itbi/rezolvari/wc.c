// Problema nr. 7 din Fisiere, directoare

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// Memoria folosita in program este limitata de consanta BUF_SIZE
#define BUF_SIZE 4096
char buf[BUF_SIZE];

void printResult(int options,size_t l,size_t w,size_t c,char* fileName){
    if (options & 1)printf("   %zu",l);
    if (options & 2)printf("  %zu",w);
    if (options & 4)printf("  %zu",c);
    printf("  %s\n",fileName);
}

void parseFile(FILE* file, size_t *l,size_t *w,size_t *c){
    size_t readCount;
    int inWord = 0;
    while((readCount = fread(buf,sizeof(char),BUF_SIZE,file)) > 0){
        (*c)+=readCount;
        for (size_t j = 0; j < readCount; ++j) {
            if (isspace(buf[j])) {
                if (buf[j] == '\n') ++(*l);
                inWord = 0;
            } else {
                if (!inWord) {
                    ++(*w);      
                    inWord = 1;
                }
            }
        }
    }
}

int main(int argc, char** argv){
    // Optiunile sunt stocate ca flaguri pe biti
    // bit x0 -> l (linii)
    // bit x1 -> w (cuvinte)
    // bit x2 -> c (caractere)
    int options = 0;
    int fileIndex = argc;
    
    // parseaza optiunile
    for(int i = 1 ; i < argc; i++){
        if (argv[i][0] == '-' && strlen(argv[i]) > 1){
            int len = strlen(argv[i]);
            for(int j = 1; j < len;j++){
                switch (argv[i][j]) {
                case 'l': options |= 1; break;
                case 'w': options |= 2; break;
                case 'c': options |= 4; break;
                default:
                    fprintf(stderr,"Optiune invalida: %c\n", argv[i][j]);
                    exit(EXIT_FAILURE);
                }
            }
        } else {
            fileIndex = i; 
            break; 
        }
    }
    
    // Daca nu a fost selectata nici o optiune => implicit toate 
    if(options == 0) options = 7;
    
    // fileIndex contine primul index in argv catre un nume de fisier sau "-" (stdin)
    int startIndex = fileIndex;
    int endIndex = argc;

    size_t ct=0,wt=0,lt=0;
    if (startIndex == endIndex){
        // Programul a fost apelat fara fisiere => citim de la stdin si ne oprim la ctrl+d (EOF)
        parseFile(stdin,&lt,&wt,&ct);
        printResult(options,lt,wt,ct,"");
        exit(EXIT_SUCCESS);
    }

    FILE* file;
    size_t c=0,w=0,l=0;
    for(startIndex; startIndex < endIndex; ++startIndex){
        c=w=l=0;

        if (strcmp(argv[startIndex],"-") == 0){
            file = stdin;
        }else{
            if((file = fopen(argv[startIndex],"r")) == NULL){
                // Daca fisierul nu s-a putut deschide, afisam eroarea pentru 
                // fisierul respectiv si incercam sa parsam celalate fisiere ramase
                perror(argv[startIndex]);
                continue;
            }
        }
        parseFile(file,&l,&w,&c);
        lt += l;wt += w;ct += c;
        printResult(options,l,w,c,argv[startIndex]);
        if (file != stdin)
            fclose(file);
    }

    // Daca avem mai mult de 1 fisier, afisam si totalul
    if (endIndex - fileIndex > 1)  printResult(options,lt,wt,ct,"total");

    exit(EXIT_SUCCESS);
}