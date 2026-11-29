#pragma once
typedef enum DATA_TYPE{
    INT,
    CHAR,
    FLOAT,
    STRING,
}DATA_TYPE;

typedef struct BinaryNode{
    void* data;
    struct BinaryNode* left;
    struct BinaryNode* right;
}BinaryNode;

typedef struct BinaryTree{
    BinaryNode* root;
    DATA_TYPE type;
}BinaryTree;

typedef enum TRAVERSAL_STRATEGY{
    BREADTH_FIRST,
    IN_ORDER,
    PRE_ORDER,
    POST_ORDER
}TRAVERSAL_STRATEGY;

// BINARY TREE
BinaryTree* binaryTreeCreate(BinaryNode* root,DATA_TYPE type);
void binaryTreeFree(BinaryTree* btree);
void binaryTreePrint(BinaryTree* root,TRAVERSAL_STRATEGY strategy);

// BINARY NODE
BinaryNode* binaryNodeCreate(void* data, BinaryNode* left, BinaryNode* right);
void binaryNodeFree(BinaryNode* node);