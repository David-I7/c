#include "binaryTree.h"
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

void binaryTreeBFS(BinaryTree* btree){
    int pipes[2];
    pipe(pipes);

    int write_fd=pipes[1],read_fd=pipes[0];
    write(write_fd,&btree->root,sizeof(BinaryNode*));
    
    BinaryNode* cur;
    int size = 1;
    while(size > 0){
        read(read_fd,&cur,sizeof(BinaryNode *));
        printf("%d ", *(int*)cur->data);
        
        if (cur->left){
            write(write_fd, &cur->left, sizeof(BinaryNode*));
            size++;
        }
        if (cur->right){
            write(write_fd, &cur->right, sizeof(BinaryNode*));
            size++;
        }

        --size;
    }

    puts("");
    close(read_fd);
    close(write_fd);
}

int main(){
    int*data[10];
    for(int i = 0 ; i < 10;++i){
        data[i] = malloc(sizeof(int));
        *data[i] = i;
    } 

    BinaryNode* nine= binaryNodeCreate(data[9],NULL,NULL);
    BinaryNode* eight= binaryNodeCreate(data[8],NULL,NULL);
    BinaryNode* seven= binaryNodeCreate(data[7],NULL,NULL);
    BinaryNode* six= binaryNodeCreate(data[6],NULL,NULL);
    BinaryNode* five= binaryNodeCreate(data[5],NULL,NULL);
    BinaryNode* four= binaryNodeCreate(data[4],NULL,NULL);
    BinaryNode* three= binaryNodeCreate(data[3],NULL,NULL);
    BinaryNode* two= binaryNodeCreate(data[2],NULL,NULL);
    BinaryNode* one= binaryNodeCreate(data[1],NULL,NULL);
    BinaryNode* zero= binaryNodeCreate(data[0],NULL,NULL);

    zero->left = one;
    zero->right = two;
    one->left = three;
    one->right = four;
    two->left = five;
    two->right = six;
    three->left = seven;
    three->right = eight;
    four->left = nine;

    BinaryTree* btree= binaryTreeCreate(zero,INT);

    binaryTreeBFS(btree);
}