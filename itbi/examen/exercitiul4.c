#include <stdlib.h>
#include <stdio.h>

#define BUF_SIZE 4096
char buf[BUF_SIZE];

long max(long a, long b){
    return a >= b ? a : b;
}

long simetric(const char* fis){
    FILE* f = fopen(fis,"r+");
    if (f==NULL){
        perror(fis);
        return -1;
    }
    fseek(f,0,SEEK_END);
    long fileSize = ftell(f);
    
    long offset = fileSize;
    int i = 0;    
    size_t nread;
    do{
        fseek(f,max(offset - BUF_SIZE,0),SEEK_SET);
        int rCount = offset - BUF_SIZE >=0 ? BUF_SIZE : offset;
        nread = fread(buf,sizeof(char),rCount,f);
        
        for(int i = 0 ; i < nread / 2;++i){
            char tmp = buf[i];
            buf[i] = buf[nread-i-1];
            buf[nread-i-1] = tmp;
        }

        long seek =offset - BUF_SIZE >=0 ? BUF_SIZE * i :  max(0,BUF_SIZE *(i-1) + offset);
        fseek(f,seek,SEEK_END);
        fwrite(buf,nread,sizeof(char),f);
        ++i;
        offset -= BUF_SIZE;
    }while (offset >= 0);

    fclose(f);
    return fileSize;
}

int main(){
    simetric("file.txt");
}