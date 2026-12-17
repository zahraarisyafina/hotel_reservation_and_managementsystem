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

void createBST(BSTRoom &treeRoom); // Membuat BST kosong
adrNodeBST allocateBST(adrRoom pRoom); // Membuat node BST
void insertBST(adrNodeBST &root, adrRoom pRoom); // Menambahkan data room ke BST
adrRoom searchBST(adrNodeBST root, string roomNumber); // Mencari room berdasarkan room number
void inorder(adrNodeBST root); // Menampilkan data room secara inorder
void cariRoomByNumber(BSTRoom treeRoom); // Procedure tambahan

#endif //BSTROOMNUMBER_H_INCLUDED
