#include <iostream>
#include "guest.h"
#include "room .h"
#include "reservation.h"
#include "bst.h"

using namespace std;

int main() {
    ListGuest LG;
    ListRoom LR;
    BSTRoom treeRoom;
    int pilihan = -1;
    int subPilihan = -1;

    createList(LG);
    createList(LR);
    createBST(treeRoom);

    // Dummy Guest
    infotypeGuest G1 = {"G001", "Zahra", "081234567801"};
    infotypeGuest G2 = {"G002", "Grasfi", "081234567802"};
    infotypeGuest G3 = {"G003", "Thania", "081234567803"};
    infotypeGuest G4 = {"G004", "Citra", "081234567804"};
    infotypeGuest G5 = {"G005", "Kevin", "081234567805"};
    infotypeGuest G6 = {"G006", "Nadia", "081234567806"};

    adrGuest P1 = createElement(G1);
    adrGuest P2 = createElement(G2);
    adrGuest P3 = createElement(G3);
    adrGuest P4 = createElement(G4);
    adrGuest P5 = createElement(G5);
    adrGuest P6 = createElement(G6);

    insertFirst(LG, P1);
    insertFirst(LG, P2);
    insertFirst(LG, P3);
    insertFirst(LG, P4);
    insertFirst(LG, P5);
    insertFirst(LG, P6);

    // Dummy Room
    infotypeRoom R1 = {"R001", "101", "Standard", 300000, 2, "Available"};
    infotypeRoom R2 = {"R002", "102", "Standard", 300000, 2, "Available"};
    infotypeRoom R3 = {"R003", "201", "Deluxe", 500000, 2, "Available"};
    infotypeRoom R4 = {"R004", "202", "Deluxe", 500000, 2, "Available"};
    infotypeRoom R5 = {"R005", "301", "Suite", 800000, 4, "Available"};
    infotypeRoom R6 = {"R006", "302", "Suite", 800000, 4, "Available"};

    adrRoom PR1 = createElement(R1);
    insertLast(LR, PR1);
    insertBST(treeRoom.root, PR1);

    adrRoom PR2 = createElement(R2);
    insertLast(LR, PR2);
    insertBST(treeRoom.root, PR2);

    adrRoom PR3 = createElement(R3);
    insertLast(LR, PR3);
    insertBST(treeRoom.root, PR3);

    adrRoom PR4 = createElement(R4);
    insertLast(LR, PR4);
    insertBST(treeRoom.root, PR4);

    adrRoom PR5 = createElement(R5);
    insertLast(LR, PR5);
    insertBST(treeRoom.root, PR5);

    adrRoom PR6 = createElement(R6);
    insertLast(LR, PR6);
    insertBST(treeRoom.root, PR6);

    // Dummy Reservation
    infotypeReservation RS1 = {"RSV01", "20/12/2026", "22/12/2026", 2, 600000, "Confirmed"};
    infotypeReservation RS2 = {"RSV02", "21/12/2026", "24/12/2026", 2, 1500000, "Confirmed"};
    infotypeReservation RS3 = {"RSV03", "25/12/2026", "27/12/2026", 3, 1600000, "Confirmed"};

    adrReservation PRS1 = createElement(RS1, PR1);
    adrReservation PRS2 = createElement(RS2, PR3);
    adrReservation PRS3 = createElement(RS3, PR5);

    insertFirst(P1, PRS1); // ID G001 Zahra
    insertFirst(P2, PRS2); // ID G002 Grasfi
    insertFirst(P1, PRS3); // ID G001 Zahra

    PR1->info.roomStatus = "Reserved";
    PR3->info.roomStatus = "Reserved";
    PR5->info.roomStatus = "Reserved";

    while (pilihan != 0) {
        cout << "\n===== HOTEL RESERVATION SYSTEM =====\n";
        cout << "1. Menu Guest\n";
        cout << "2. Menu Room & BST\n";
        cout << "3. Menu Reservation\n";
        cout << "0. Keluar\n";
        cout << "Pilihan: ";
        cin >> pilihan;

        if (pilihan == 1) {
            subPilihan = -1;
            while (subPilihan != 0) {
                cout << "\n--- MENU GUEST ---\n";
                cout << "1. Tambah Guest\n";
                cout << "2. Tampilkan Semua Guest\n";
                cout << "3. Cari Guest berdasarkan ID\n";
                cout << "4. Cari Guest berdasarkan Nama\n";
                cout << "5. Tampilkan Guest Ascending\n";
                cout << "6. Tampilkan Guest Descending\n";
                cout << "7. Update Guest\n";
                cout << "8. Delete Guest Pertama\n";
                cout << "0. Kembali\n";
                cout << "Pilihan: ";
                cin >> subPilihan;

                if (subPilihan == 1) {
                    tambahGuest(LG);
                } else if (subPilihan == 2) {
                    showGuest(LG);
                } else if (subPilihan == 3) {
                    cariGuestByID(LG);
                } else if (subPilihan == 4) {
                    cariGuestByName(LG);
                } else if (subPilihan == 5) {
                    urutGuestAscending(LG);
                } else if (subPilihan == 6) {
                    urutGuestDescending(LG);
                } else if (subPilihan == 7) {
                    updateGuest(LG);
                } else if (subPilihan == 8) {
                    adrGuest pHapus;
                    deleteFirst(LG, pHapus);
                    if (pHapus != nullptr) {
                        cout << "Guest " << pHapus->info.idGuest << " berhasil dihapus!\n";
                    } else {
                        cout << "List Guest kosong!\n";
                    }
                } else if (subPilihan != 0) {
                    cout << "Pilihan tidak valid!\n";
                }
            }
        } else if (pilihan == 2) {
            subPilihan = -1;
            while (subPilihan != 0) {
                cout << "\n--- MENU ROOM & BST ---\n";
                cout << "1. Tambah Room\n";
                cout << "2. Tampilkan Semua Room (List)\n";
                cout << "3. Tampilkan Room Terurut (Inorder BST)\n";
                cout << "4. Cari Room berdasarkan ID\n";
                cout << "5. Cari Room berdasarkan Nomor (BST)\n";
                cout << "6. Update Room\n";
                cout << "7. Delete Room\n";
                cout << "8. Tampilkan Room Termurah dan Termahal\n";
                cout << "0. Kembali\n";
                cout << "Pilihan: ";
                cin >> subPilihan;

                if (subPilihan == 1) {
                    tambahRoom(LR, treeRoom);
                } else if (subPilihan == 2) {
                    showRoom(LR);
                } else if (subPilihan == 3) {
                    cout << "\n===== ROOM TERURUT (INORDER BST) =====\n";
                    if (treeRoom.root == nullptr) {
                        cout << "BST Room kosong!\n";
                    } else {
                        inorder(treeRoom.root);
                    }
                } else if (subPilihan == 4) {
                    cariRoomByID(LR);
                } else if (subPilihan == 5) {
                    cariRoomByNumber(treeRoom);
                } else if (subPilihan == 6) {
                    updateRoom(LR);
                } else if (subPilihan == 7) {
                    deleteRoom(LR, treeRoom, LG);
                } else if (subPilihan == 8) {
                    showRoomTermurahTermahal(LR);
                } else if (subPilihan != 0) {
                    cout << "Pilihan tidak valid!\n";
                }
            }
        } else if (pilihan == 3) {
            subPilihan = -1;
            while (subPilihan != 0) {
                cout << "\n--- MENU RESERVATION ---\n";
                cout << "1. Tambah Reservation\n";
                cout << "2. Tampilkan Reservation Guest\n";
                cout << "3. Update Reservation\n";
                cout << "4. Delete Reservation\n";
                cout << "0. Kembali\n";
                cout << "Pilihan: ";
                cin >> subPilihan;

                if (subPilihan == 1) {
                    tambahReservation(LG, LR);
                } else if (subPilihan == 2) {
                    tampilReservationByGuest(LG);
                } else if (subPilihan == 3) {
                    updateReservation(LG);
                } else if (subPilihan == 4) {
                    string idGuest, idReservation;
                    adrGuest pGuest;
                    cout << "Masukkan ID Guest: ";
                    cin >> idGuest;
                    searchGuest(LG, idGuest, pGuest);
                    if (pGuest != nullptr) {
                        cout << "Masukkan ID Reservation: ";
                        cin >> idReservation;
                        deleteReservation(pGuest, idReservation);
                    } else {
                        cout << "Guest tidak ditemukan!\n";
                    }
                } else if (subPilihan != 0) {
                    cout << "Pilihan tidak valid!\n";
                }
            }
        } else if (pilihan == 0) {
            cout << "Terima kasih telah menggunakan program!\n";
        } else {
            cout << "Pilihan tidak valid!\n";
        }
    }

    return 0;
}
