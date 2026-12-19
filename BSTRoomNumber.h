#ifndef BSTROOMNUMBER_H_INCLUDED
#define BSTROOMNUMBER_H_INCLUDED

#include <iostream>
#include "room.h"

using namespace std;

typedef struct NodeBST *adrNodeBST;

struct NodeBST {
    adrRoom info;
    adrNodeBST left;
    adrNodeBST right;
};

struct BSTRoom {
    adrNodeBST root;
};

void createBST(BSTRoom &treeRoom);
adrNodeBST allocateBST(adrRoom pRoom);
void insertBST(adrNodeBST &root, adrRoom pRoom);
adrRoom searchBST(adrNodeBST root, string roomNumber);
void inorder(adrNodeBST root);
void cariRoomByNumber(BSTRoom treeRoom);
void deleteBST(adrNodeBST &root, string roomNumber);

#endif // BSTROOMNUMBER_H_INCLUDED
