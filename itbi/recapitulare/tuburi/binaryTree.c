#include "binaryTree.h"
#include <stdlib.h>
#include <stdio.h>

// BINARY NODE
BinaryNode* binaryNodeCreate(void* data, BinaryNode* left, BinaryNode* right){
    BinaryNode* node = malloc(sizeof(BinaryNode));
    node->data = data;
    node->left = left;
    node->right = right;
    return node;
};

void binaryNodeFree(BinaryNode* node){
    if (node->left != NULL) binaryNodeFree(node->left);
    if (node->right != NULL) binaryNodeFree(node->right);

    free(node->data);
    free(node);
}

// BINARY TREE
BinaryTree* binaryTreeCreate(BinaryNode* root,DATA_TYPE type){
    BinaryTree* bt = malloc(sizeof(BinaryTree));
    if (bt == NULL) return NULL;

    bt->root = root;
    bt->type = type;
    return bt;
};
void binaryTreeFree(BinaryTree* btree){
    binaryNodeFree(btree->root);
    free(btree);
};

void printINT(void* data){
    printf("%d ",*(int*)data);
}
void printFLOAT(void* data){
    printf("%f ",*(float*)data);
}
void printSTRING(void* data){
    printf("%s ",*(char**)data);
}
void printCHAR(void* data){
    printf("%c ",*(char*)data);
}

void (*printers[])(void*) ={printINT,printCHAR,printFLOAT,printSTRING};

void binaryTreeInOrderTraversal(BinaryNode* root,DATA_TYPE type){
    if (root->left) binaryTreeInOrderTraversal(root->left,type);

    printers[type](root->data);

    if (root->right) binaryTreeInOrderTraversal(root->right,type);
}

void binaryTreePreOrderTraversal(BinaryNode* root,DATA_TYPE type){
    printers[type](root->data);
    
    if (root->left) binaryTreePreOrderTraversal(root->left,type);

    if (root->right) binaryTreePreOrderTraversal(root->right,type);
}

void binaryTreePostOrderTraversal(BinaryNode* root,DATA_TYPE type){
    if (root->left) binaryTreePostOrderTraversal(root->left,type);
    
    if (root->right) binaryTreePostOrderTraversal(root->right,type);
    
    printers[type](root->data);
}

void binaryTreeBreadthFirstTraversal(BinaryNode* root,DATA_TYPE type){
    if (root == NULL) return;
    if (root->left == NULL && root->right == NULL){
        printers[type](root->data);
        return;
    }

    int capacity = 5;
    int size = 0;
    BinaryNode** q = malloc(sizeof(BinaryNode*) * capacity);
    q[0] = root;
    ++size;

    while(size > 0){
        int curSize = size;

        for(int i = 0 ;i < curSize;++i){
            BinaryNode* node = q[0];
    
            if (size == 1){
                q[0] = NULL;
            }else{
                for(int i = 0; i < size-1;++i){
                    q[i] = q[i+1];
                }
            }
             --size;
    
            if (node->left) q[size++] = node->left;
            
            if (size == capacity -1){
                capacity*=2;
                q = realloc(q,sizeof(BinaryNode*) * capacity);
            } 
            
            if (node->right) q[size++] = node->right;
            printers[type](node->data);
        }
    }

    free(q);
}

void binaryTreePrint(BinaryTree* btree,TRAVERSAL_STRATEGY strategy){
    switch (strategy)
    {
    case IN_ORDER:
        binaryTreeInOrderTraversal(btree->root,btree->type);
        break;
    case PRE_ORDER:
        binaryTreePreOrderTraversal(btree->root,btree->type);
        break;
    case POST_ORDER:
        binaryTreePostOrderTraversal(btree->root,btree->type);
        break;
    case BREADTH_FIRST:
        binaryTreeBreadthFirstTraversal(btree->root,btree->type);
        break;
    
    default:
        break;
    }

    puts("");
};



// int main(){
//     int*data[10];
//     for(int i = 0 ; i < 10;++i){
//         data[i] = malloc(sizeof(int));
//         *data[i] = i;
//     } 

//     BinaryNode* nine= binaryNodeCreate(data[9],NULL,NULL);
//     BinaryNode* eight= binaryNodeCreate(data[8],NULL,NULL);
//     BinaryNode* seven= binaryNodeCreate(data[7],NULL,NULL);
//     BinaryNode* six= binaryNodeCreate(data[6],NULL,NULL);
//     BinaryNode* five= binaryNodeCreate(data[5],NULL,NULL);
//     BinaryNode* four= binaryNodeCreate(data[4],NULL,NULL);
//     BinaryNode* three= binaryNodeCreate(data[3],NULL,NULL);
//     BinaryNode* two= binaryNodeCreate(data[2],NULL,NULL);
//     BinaryNode* one= binaryNodeCreate(data[1],NULL,NULL);
//     BinaryNode* zero= binaryNodeCreate(data[0],NULL,NULL);

//     zero->left = one;
//     zero->right = two;
//     one->left = three;
//     one->right = four;
//     two->left = five;
//     two->right = six;
//     three->left = seven;
//     three->right = eight;
//     four->left = nine;

//     BinaryTree* btree= binaryTreeCreate(zero,INT);
//     binaryTreePrint(btree,IN_ORDER);
//     binaryTreePrint(btree,PRE_ORDER);
//     binaryTreePrint(btree,POST_ORDER);
//     binaryTreePrint(btree,BREADTH_FIRST);
// }