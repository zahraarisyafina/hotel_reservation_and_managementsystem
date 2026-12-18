#include <iostream>
#include "guest.h"
#include "room.h"
#include "reservation.h"
#include "BSTRoomNumber.h"

using namespace std;

int main() {
    ListGuest LG;
    ListRoom LR;
    BSTRoom treeRoom;
    int pilihan = -1;

    createList(LG);
    createList(LR);
    createBST(treeRoom);

    // Dummy Room
    infotypeRoom R1 = {"R001", "101", "Standard", 300000, 2, "Available"};
    infotypeRoom R2 = {"R002", "102", "Standard", 300000, 2, "Available"};
    infotypeRoom R3 = {"R003", "201", "Deluxe", 500000, 2, "Available"};
    infotypeRoom R4 = {"R004", "202", "Deluxe", 500000, 2, "Available"};
    infotypeRoom R5 = {"R005", "301", "Suite", 800000, 4, "Available"};
    infotypeRoom R6 = {"R006", "302", "Suite", 800000, 4, "Available"};

    adrRoom P1 = createElement(R1);
    insertLast(LR, P1);
    insertBST(treeRoom.root, P1);

    adrRoom P2 = createElement(R2);
    insertLast(LR, P2);
    insertBST(treeRoom.root, P2);

    adrRoom P3 = createElement(R3);
    insertLast(LR, P3);
    insertBST(treeRoom.root, P3);

    adrRoom P4 = createElement(R4);
    insertLast(LR, P4);
    insertBST(treeRoom.root, P4);

    adrRoom P5 = createElement(R5);
    insertLast(LR, P5);
    insertBST(treeRoom.root, P5);

    adrRoom P6 = createElement(R6);
    insertLast(LR, P6);
    insertBST(treeRoom.root, P6);


    while (pilihan != 0) {
        cout << "\n===== HOTEL RESERVATION SYSTEM =====\n";
        cout << "1. Tambah Guest\n";
        cout << "2. Tambah Room\n";
        cout << "3. Tambah Reservation\n";
        cout << "4. Tampilkan Semua Guest\n";
        cout << "5. Tampilkan Semua Room\n";
        cout << "6. Tampilkan Reservation Guest\n";
        cout << "7. Cari Guest berdasarkan ID\n";
        cout << "8. Cari Room berdasarkan ID\n";
        cout << "9. Cari Room berdasarkan Nomor\n";
        cout << "10. Cari Guest berdasarkan Nama\n";
        cout << "11. Tampilkan Guest Ascending\n";
        cout << "12. Tampilkan Guest Descending\n";
        cout << "13. Update Guest\n";
        cout << "14. Update Room\n";
        cout << "15. Update Reservation\n";
        cout << "0. Keluar\n";
        cout << endl;
        cout << "Pilihan: ";
        cin >> pilihan;

        if (pilihan == 1) {
            tambahGuest(LG);
        } else if (pilihan == 2) {
            tambahRoom(LR, treeRoom);
        } else if (pilihan == 3) {
            tambahReservation(LG, LR);
        } else if (pilihan == 4) {
            showGuest(LG);
        } else if (pilihan == 5) {
            showRoom(LR);
        } else if (pilihan == 6) {
            tampilReservationByGuest(LG);
        } else if (pilihan == 7) {
            cariGuestByID(LG);
        } else if (pilihan == 8) {
            cariRoomByID(LR);
        } else if (pilihan == 9) {
            cariRoomByNumber(treeRoom);
        } else if (pilihan == 10) {
            cariGuestByName(LG);
        } else if (pilihan == 11) {
            urutGuestAscending(LG);
        } else if (pilihan == 12) {
            urutGuestDescending(LG);
        } else if (pilihan == 13) {
            updateGuest(LG);
        } else if (pilihan == 14) {
            updateRoom(LR);
        } else if (pilihan == 15) {
            updateReservation(LG);
        } else if (pilihan == 0) {
            cout << "Terima kasih telah menggunakan program!\n";
        } else {
            cout << "Pilihan tidak valid!\n";
        }
    }
    return 0;
}
