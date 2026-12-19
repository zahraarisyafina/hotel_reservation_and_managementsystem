#include "BSTRoomNumber.h"

void createBST(BSTRoom &treeRoom) {
    /* I.S. : BSTRoom sudah dideklarasikan.
       F.S. : BST terbentuk dalam keadaan kosong dengan root bernilai nullptr.*/
    treeRoom.root = nullptr;
}

adrNodeBST allocateBST(adrRoom pRoom) {
    /*I.S. : Tersedia pointer adrRoom yang menunjuk ke data kamar.
      F.S. : Terbentuk node BST baru yang menyimpan pointer adrRoom dengan left dan right bernilai nullptr.*/
    adrNodeBST p = new NodeBST;

    p->info = pRoom;
    p->left = nullptr;
    p->right = nullptr;

    return p;
}

void insertBST(adrNodeBST &root, adrRoom pRoom) {
    /*I.S. : BST mungkin kosong atau sudah berisi data kamar dan tersedia pointer adrRoom yang akan dimasukkan.
      F.S. : Node kamar berhasil dimasukkan ke BST berdasarkan RoomNumber secara ascending dan nomor kamar duplikat tidak ditambahkan.*/
    if (root == nullptr) {
        root = allocateBST(pRoom);
    } else if (pRoom->info.RoomNumber < root->info->info.RoomNumber) {
        insertBST(root->left, pRoom);
    } else if (pRoom->info.RoomNumber > root->info->info.RoomNumber) {
        insertBST(root->right, pRoom);
    }
}

adrRoom searchBST(adrNodeBST root, string roomNumber) {
    /*I.S. : BST mungkin kosong atau sudah berisi data kamar dan tersedia RoomNumber yang akan dicari.
      F.S. : Mengembalikan pointer adrRoom jika kamar ditemukan atau nullptr jika kamar tidak ditemukan.*/
    if (root == nullptr) {
        return nullptr;
    } else if (root->info->info.RoomNumber == roomNumber) {
        return root->info;
    } else if (roomNumber < root->info->info.RoomNumber) {
        return searchBST(root->left, roomNumber);
    } else {
        return searchBST(root->right, roomNumber);
    }
}

void inorder(adrNodeBST root) {
    /*I.S. : BST mungkin kosong atau sudah berisi data kamar.
      F.S. : Seluruh data kamar ditampilkan secara inorder berdasarkan RoomNumber secara ascending.*/
    if (root != nullptr) {
        inorder(root->left);

        cout << "Room ID     : " << root->info->info.RoomID << endl;
        cout << "Room Number : " << root->info->info.RoomNumber << endl;
        cout << "Room Type   : " << root->info->info.roomType << endl;
        cout << "Price       : " << root->info->info.price << endl;
        cout << "Capacity    : " << root->info->info.capacity << endl;
        cout << "Status      : " << root->info->info.roomStatus << endl;
        cout << "--------------------------" << endl;

        inorder(root->right);
    }
}

void cariRoomByNumber(BSTRoom treeRoom) {
    /*I.S. : BST mungkin kosong atau sudah berisi data kamar dan tersedia RoomNumber yang akan dicari.
      F.S. : Data kamar ditampilkan jika ditemukan atau pesan bahwa kamar tidak ditemukan ditampilkan.*/
    string roomNumber;

    cout << "Masukkan Room Number: ";
    cin >> roomNumber;

    adrRoom p = searchBST(treeRoom.root, roomNumber);

    if (p != nullptr) {
        cout << "\nData Room Ditemukan\n";
        cout << "Room ID     : " << p->info.RoomID << endl;
        cout << "Room Number : " << p->info.RoomNumber << endl;
        cout << "Room Type   : " << p->info.roomType << endl;
        cout << "Price       : " << p->info.price << endl;
        cout << "Capacity    : " << p->info.capacity << endl;
        cout << "Status      : " << p->info.roomStatus << endl;
    } else {
        cout << "Room tidak ditemukan!\n";
    }
}


void deleteBST(adrNodeBST &root, string roomNumber) {
    /* I.S. : BST mungkin kosong atau sudah berisi data kamar dan tersedia RoomNumber yang akan dihapus.
       F.S. : Node dengan RoomNumber yang sesuai dihapus dari BST jika ditemukan. */
    adrNodeBST p, q;

    if (root != nullptr) {
        if (roomNumber < root->info->info.RoomNumber) {
            deleteBST(root->left, roomNumber);
        } else if (roomNumber > root->info->info.RoomNumber) {
            deleteBST(root->right, roomNumber);
        } else {
            p = root;
            if (root->left == nullptr && root->right == nullptr) {
                root = nullptr;
            }
            else if (root->left == nullptr) {
                root = root->right;
            }
            else if (root->right == nullptr) {
                root = root->left;
            }
            else {
                q = root->left;
                while (q->right != nullptr) {
                    q = q->right;
                }
                root->info = q->info;
                deleteBST(root->left, q->info->info.RoomNumber);
            }
        }
    }
}
