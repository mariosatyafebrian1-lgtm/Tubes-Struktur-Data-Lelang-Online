#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include <iostream>
#include "MLL.h"


typedef struct elmBST *adrBST;

struct elmBST {
    long long key;
    adrRelasi bid;

    adrBST left;
    adrBST right;
};

struct BST {
    adrBST root;
};

void createBST(BST &T);
bool isEmpty(BST T);
adrBST createNodeBST(adrRelasi R);
void insertBST(BST &T, adrRelasi R);
adrBST searchBST(BST T, long long key);
void deleteBST(BST &T, long long key, adrRelasi R);
adrBST deleteNodeBST(adrBST P, long long key, adrRelasi R);

adrBST findMax(adrBST P);
adrBST findMin(adrBST P);

void preOrder(adrBST P);
void inOrder(adrBST P);
void postOrder(adrBST P);
void displayDescending(adrBST P, adrBarang B);

int countNode(adrBST P);
int heightBST(adrBST P);

void deleteBidsByBarang(BST &T, adrBarang B);
adrBST deleteBidsByBarangNode(adrBST P, adrBarang B);

#endif
