#include "room.h"
#include "BSTRoomNumber.h"
#include "guest.h"

bool validIDRoom(string id) {
    /* I.S. : String ID atau nomor Room tersedia.
       F.S. : Mengembalikan false jika kosong atau diawali '-', selain itu mengembalikan true. */
    if (id == "" || id[0] == '-') {
        return false;
    }

    return true;
}

adrRoom createElement(infotypeRoom x) {
    /*I.S. : Data Room x tersedia.
      F.S. : Terbentuk elemen Room baru jika data valid atau nullptr jika data tidak valid.*/

    if (!validIDRoom(x.RoomID) || !validIDRoom(x.RoomNumber) || x.price < 0 || x.capacity <= 0) {
        return nullptr;
    }
    adrRoom p = new ElmRoom;
    p->info = x;
    p->next = nullptr;

    return p;
}

void createList(ListRoom &L) {
    /* I.S. : List Room belum terdefinisi.
       F.S. : List Room terbentuk dalam keadaan kosong. */

    L.first = nullptr;
}

void insertLast(ListRoom &L, adrRoom p) {
    /* I.S. : List Room mungkin kosong atau sudah berisi elemen dan tersedia elemen p.
       F.S. : Elemen p ditambahkan di akhir List Room. */

    adrRoom q;

    if (p != nullptr) {
        p->next = nullptr;
        if (L.first == nullptr) {
            L.first = p;
        } else {
            q = L.first;
            while (q->next != nullptr) {
                q = q->next;
            }
            q->next = p;
        }
    }
}

void deleteAfter(ListRoom &L, adrRoom prec, adrRoom &p) {
    /* I.S. : List Room terdefinisi dan prec menunjuk elemen yang memiliki elemen berikutnya.
       F.S. : Elemen setelah prec dihapus dan alamatnya disimpan di p atau nullptr jika tidak tersedia. */

    p = nullptr;

    if (L.first != nullptr && prec != nullptr && prec->next != nullptr) {
        p = prec->next;
        prec->next = p->next;
        p->next = nullptr;
    }
}

void searchRoom(ListRoom L, string roomID, adrRoom &p) {
    /* I.S. : List Room terdefinisi dan RoomID tersedia.
       F.S. : p menunjuk Room yang dicari atau nullptr jika tidak ditemukan. */

    p = L.first;
    while (p != nullptr && p->info.RoomID != roomID) {
        p = p->next;
    }
}

void updateRoom(ListRoom LR) {
    /* I.S. : List Room mungkin kosong atau sudah berisi data Room.
       F.S. : Data Room diperbarui jika Room ID ditemukan dan data valid. */

    adrRoom p;
    string id;
    string roomType;
    string roomStatus;
    float price;
    int capacity;

    cout << "\n===== UPDATE ROOM =====\n";
    if (LR.first == nullptr) {
        cout << "List Room kosong!\n";
    } else {
        cout << "Masukkan Room ID yang ingin diubah: ";
        cin >> id;
        if (!validIDRoom(id)) {
            cout << "Room ID tidak valid!\n";
        } else {
            searchRoom(LR, id, p);
            if (p == nullptr) {
                cout << "Room tidak ditemukan!\n";
            } else {
                cout << "\nData Room Saat Ini\n";
                cout << "Room Number : " << p->info.RoomNumber << endl;
                cout << "Room Type   : " << p->info.roomType << endl;
                cout << "Price       : " << p->info.price << endl;
                cout << "Capacity    : " << p->info.capacity << endl;
                cout << "Room Status : " << p->info.roomStatus << endl;
                cout << "\nMasukkan Room Type Baru: ";
                cin >> roomType;
                if (roomType == "Standard") {
                    price = 300000;
                    capacity = 2;
                } else if (roomType == "Deluxe") {
                    price = 500000;
                    capacity = 2;
                } else if (roomType == "Suite") {
                    price = 800000;
                    capacity = 4;
                } else {
                    price = -1;
                    capacity = 0;
                }
                if (price < 0) {
                    cout << "Room Type tidak valid!\n";
                } else {
                    cout << "Masukkan Room Status Baru: ";
                    cin >> roomStatus;
                    if (roomStatus != "Available" &&
                        roomStatus != "Reserved") {
                        cout << "Room Status tidak valid!\n";
                    } else {
                        p->info.roomType = roomType;
                        p->info.price = price;
                        p->info.capacity = capacity;
                        p->info.roomStatus = roomStatus;
                        cout << "\nData Room berhasil diperbarui!\n";
                    }
                }
            }
        }
    }
}

void showRoom(ListRoom L) {
    /* I.S. : List Room terdefinisi.
       F.S. : Seluruh data Room ditampilkan atau pesan list kosong ditampilkan. */

    adrRoom p = L.first;
    if (p == nullptr) {
        cout << "List Room kosong." << endl;
    } else {
        while (p != nullptr) {
            cout << "Room ID       : " << p->info.RoomID << endl;
            cout << "Room Number   : " << p->info.RoomNumber << endl;
            cout << "Room Type     : " << p->info.roomType << endl;
            cout << "Price         : " << p->info.price << endl;
            cout << "Capacity      : " << p->info.capacity << endl;
            cout << "Room Status   : " << p->info.roomStatus << endl;
            cout << "-----------------------------" << endl;
            p = p->next;
        }
    }
}

void tambahRoom(ListRoom &LR, BSTRoom &treeRoom) {
    /* I.S. : List Room dan BST mungkin kosong atau sudah berisi data kamar.
       F.S. : Room baru ditambahkan ke List Room dan BST jika seluruh data valid dan tidak duplikat. */

    infotypeRoom dataRoom;
    adrRoom p;
    adrRoom cari;
    adrRoom cariNomor;

    cout << "\n===== TAMBAH ROOM =====\n";

    cout << "Room ID       : ";
    cin >> dataRoom.RoomID;

    if (!validIDRoom(dataRoom.RoomID)) {
        cout << "Room ID tidak valid!\n";
    } else {
        searchRoom(LR, dataRoom.RoomID, cari);

        if (cari != nullptr) {
            cout << "Room ID sudah digunakan!\n";
        } else {
            cout << "Room Number   : ";
            cin >> dataRoom.RoomNumber;

            if (!validIDRoom(dataRoom.RoomNumber)) {
                cout << "Room Number tidak valid!\n";
            } else {
                cariNomor = searchBST(treeRoom.root, dataRoom.RoomNumber);

                if (cariNomor != nullptr) {
                    cout << "Room Number sudah digunakan!\n";
                } else {
                    cout << "Room Type (Standard/Deluxe/Suite): ";
                    cin >> dataRoom.roomType;

                    if (dataRoom.roomType == "Standard") {
                        dataRoom.price = 300000;
                        dataRoom.capacity = 2;
                    } else if (dataRoom.roomType == "Deluxe") {
                        dataRoom.price = 500000;
                        dataRoom.capacity = 2;
                    } else if (dataRoom.roomType == "Suite") {
                        dataRoom.price = 800000;
                        dataRoom.capacity = 4;
                    } else {
                        dataRoom.price = -1;
                    }

                    if (dataRoom.price < 0) {
                        cout << "Room Type tidak valid!\n";
                    } else {
                        dataRoom.roomStatus = "Available";

                        p = createElement(dataRoom);

                        if (p != nullptr) {
                            insertLast(LR, p);
                            insertBST(treeRoom.root, p);

                            cout << "\nRoom berhasil ditambahkan!\n";
                            cout << "Room ID     : " << p->info.RoomID << endl;
                            cout << "Room Number : " << p->info.RoomNumber << endl;
                            cout << "Room Type   : " << p->info.roomType << endl;
                            cout << "Price       : " << p->info.price << endl;
                            cout << "Capacity    : " << p->info.capacity << endl;
                            cout << "Status      : " << p->info.roomStatus << endl;
                        } else {
                            cout << "Room gagal ditambahkan!\n";
                        }
                    }
                }
            }
        }
    }
}

void cariRoomByID(ListRoom LR) {
    /* I.S. : List Room mungkin kosong atau sudah berisi data kamar dan tersedia RoomID yang akan dicari.
       F.S. : Data Room ditampilkan jika ditemukan atau pesan tidak ditemukan ditampilkan. */

    string roomID;
    adrRoom p;

    cout << "\n===== CARI ROOM BERDASARKAN ID =====\n";
    cout << "Masukkan Room ID: ";
    cin >> roomID;
    searchRoom(LR, roomID, p);
    if (p != nullptr) {
        cout << "\nData Room Ditemukan\n";
        cout << "Room ID       : " << p->info.RoomID << endl;
        cout << "Room Number   : " << p->info.RoomNumber << endl;
        cout << "Room Type     : " << p->info.roomType << endl;
        cout << "Price         : " << p->info.price << endl;
        cout << "Capacity      : " << p->info.capacity << endl;
        cout << "Room Status   : " << p->info.roomStatus << endl;
    } else {
        cout << "Room tidak ditemukan!\n";
    }
}


bool roomDipakaiReservation(ListGuest LG, adrRoom room) {
    /* I.S. : List Guest dan pointer Room tersedia.
       F.S. : Mengembalikan true jika Room sedang dipakai pada reservasi tamu, selain itu false. */
    adrGuest g = LG.first;
    adrReservation r;
    bool dipakai = false;

    while (g != nullptr && !dipakai) {
        r = g->firstReservation;
        while (r != nullptr && !dipakai) {
            if (r->room == room) {
                dipakai = true;
            } else {
                r = r->next;
            }
        }

        g = g->next;
    }
    return dipakai;
}


void deleteRoom(ListRoom &LR, BSTRoom &treeRoom, ListGuest &LG) {
    /* I.S. : List Room, BST, dan List Guest mungkin kosong atau sudah berisi data.
       F.S. : Data Room dihapus dari List Room dan BST jika ditemukan dan tidak sedang dipesan. */
    string roomNumber;
    adrRoom p, prec, q;

    cout << "\n===== DELETE ROOM =====" << endl;

    if (LR.first == nullptr) {
        cout << "List Room kosong!" << endl;
    } else {
        cout << "Masukkan Room Number yang ingin dihapus: ";
        cin >> roomNumber;
        p = nullptr;
        q = LR.first;
        while (q != nullptr && q->info.RoomNumber != roomNumber) {
            q = q->next;
        }
        p = q;
        if (p == nullptr) {
            cout << "Room Number tidak ditemukan!" << endl;
        } else if (roomDipakaiReservation(LG, p)) {
            cout << "Room sedang dipesan dan tidak dapat dihapus!" << endl;
        } else {
            prec = nullptr;
            q = LR.first;

            while (q != nullptr && q != p) {
                prec = q;
                q = q->next;
            }
            deleteBST(treeRoom.root, roomNumber);
            if (prec == nullptr) {
                LR.first = p->next;
            } else {
                deleteAfter(LR, prec, p);
            }
            cout << "Room berhasil dihapus!" << endl;
        }
    }
}


void showRoomTermurahTermahal(ListRoom L) {
    /* I.S. : List Room mungkin kosong atau sudah berisi data Room.
       F.S. : Menampilkan seluruh Room dengan harga termurah dan termahal atau pesan list kosong. */
    adrRoom p;
    float hargaTermurah, hargaTermahal;

    cout << "\n===== ROOM TERMURAH DAN TERMAHAL =====" << endl;

    if (L.first == nullptr) {
        cout << "List Room kosong!" << endl;
    } else {

        p = L.first;
        hargaTermurah = p->info.price;
        hargaTermahal = p->info.price;

        while (p != nullptr) {
            if (p->info.price < hargaTermurah) {
                hargaTermurah = p->info.price;
            }
            if (p->info.price > hargaTermahal) {
                hargaTermahal = p->info.price;
            }
            p = p->next;
        }
        cout << "\n--- KAMAR TERMURAH ---" << endl;
        p = L.first;
        while (p != nullptr) {
            if (p->info.price == hargaTermurah) {
                cout << "Room ID     : " << p->info.RoomID << endl;
                cout << "Room Number : " << p->info.RoomNumber << endl;
                cout << "Room Type   : " << p->info.roomType << endl;
                cout << "Price       : Rp" << p->info.price << endl;
                cout << "------------------------" << endl;
            }
            p = p->next;
        }
        cout << "\n--- KAMAR TERMAHAL ---" << endl;
        p = L.first;
        while (p != nullptr) {
            if (p->info.price == hargaTermahal) {
                cout << "Room ID     : " << p->info.RoomID << endl;
                cout << "Room Number : " << p->info.RoomNumber << endl;
                cout << "Room Type   : " << p->info.roomType << endl;
                cout << "Price       : Rp" << p->info.price << endl;
                cout << "------------------------" << endl;
            }
            p = p->next;
        }
    }
}
