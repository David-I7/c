#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int EXIT(int x){
    exit(x);
    return -1;
}

int main(){
    int x = 0;
    for(fork(); !fork();EXIT(x)){
        for(! fork(); EXIT(x); fork()){
            for(EXIT(x); fork(); !fork());
        }
    }
    printf("%d\n",++x);
}

// P0
// ├── P1
// │   └── P3
// │       └── P5
// └── P2
//     └── P4