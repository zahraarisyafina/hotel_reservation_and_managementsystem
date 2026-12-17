#include "reservation.h"
#include "guest.h"
#include "room.h"

bool validIDReservation(string id) {
    if (id == "" || id[0] == '-') {
        return false;
    }

    return true;
}

bool tahunKabisat(int tahun) {
    return (tahun % 400 == 0 || (tahun % 4 == 0 && tahun % 100 != 0));
}

int jumlahHariDalamBulan(int bulan, int tahun) {
    if (bulan == 2) {
        if (tahunKabisat(tahun)) {
            return 29;
        }
        else {
            return 28;
        }
    }
    else if (bulan == 4 || bulan == 6 || bulan == 9 || bulan == 11) {
        return 30;
    }
    else {
        return 31;
    }
}

// Memvalidasi dan memisahkan tanggal
bool parsingTanggal(string tanggal, int &hari, int &bulan, int &tahun) {
    if (tanggal.length() != 10 ||
        tanggal[2] != '/' || tanggal[5] != '/') {
        return false;
    }

    for (int i = 0; i < 10; i++) {
        if (i != 2 && i != 5) {
            if (tanggal[i] < '0' || tanggal[i] > '9') {
                return false;
            }
        }
    }

    hari = (tanggal[0] - '0') * 10 + (tanggal[1] - '0');
    bulan = (tanggal[3] - '0') * 10 + (tanggal[4] - '0');
    tahun = (tanggal[6] - '0') * 1000 + (tanggal[7] - '0') * 100 + (tanggal[8] - '0') * 10 +
            (tanggal[9] - '0');

    if (tahun < 1 || bulan < 1 || bulan > 12) {
        return false;
    }

    if (hari < 1 || hari > jumlahHariDalamBulan(bulan, tahun)) {
        return false;
    }

    return true;
}

int tanggalKeHari(int hari, int bulan, int tahun) {
    int totalHari = hari;

    for (int i = 1; i < tahun; i++) {
        if (tahunKabisat(i)) {
            totalHari += 366;
        } else {
            totalHari += 365;
        }
    }

    for (int i = 1; i < bulan; i++) {
        totalHari += jumlahHariDalamBulan(i, tahun);
    }

    return totalHari;
}

int hitungMalam(string checkIn, string checkOut) {
    int hari1, bulan1, tahun1;
    int hari2, bulan2, tahun2;

    if (!parsingTanggal(checkIn, hari1, bulan1, tahun1) || !parsingTanggal(checkOut, hari2, bulan2, tahun2)) {
        return 0;
    }

    int tanggalMasuk = tanggalKeHari(hari1, bulan1, tahun1);
    int tanggalKeluar = tanggalKeHari(hari2, bulan2, tahun2);

    if (tanggalKeluar <= tanggalMasuk) {
        return 0;
    }

    return tanggalKeluar - tanggalMasuk;
}

bool reservationIDExists(ListGuest LG, string id) {
    adrGuest pGuest = LG.first;
    adrReservation pReservation;

    while (pGuest != nullptr) {
        pReservation = pGuest->firstReservation;

        while (pReservation != nullptr) {
            if (pReservation->info.IdReservation == id) {
                return true;
            }

            pReservation = pReservation->next;
        }

        pGuest = pGuest->next;
    }

    return false;
}

adrReservation createElement(infotypeReservation x, adrRoom room) {
    // I.S. : Data Reservation x dan alamat Room tersedia.
    // F.S. : Terbentuk elemen Reservation baru jika data valid atau nullptr jika tidak valid.

    if (!validIDReservation(x.IdReservation) ||
        x.totalGuest <= 0 ||
        x.totalPrice < 0 ||
        room == nullptr) {
        return nullptr;
    }

    adrReservation p = new ElmReservation;

    p->info = x;
    p->next = nullptr;
    p->room = room;

    return p;
}


void insertLast(adrGuest guest, adrReservation p) {
    // I.S. : Guest dan p menunjuk elemen yang valid.
    // F.S. : Reservation p ditambahkan di akhir daftar Reservation Guest.

    adrReservation q;

    if (guest != nullptr && p != nullptr) {
        p->next = nullptr;

        if (guest->firstReservation == nullptr) {
            guest->firstReservation = p;
        } else {
            q = guest->firstReservation;

            while (q->next != nullptr) {
                q = q->next;
            }

            q->next = p;
        }
    }
}

void deleteLast(adrGuest guest, adrReservation &p) {
    // I.S. : Guest menunjuk elemen Guest yang valid.
    // F.S. : Reservation terakhir dihapus dari daftar Guest dan alamatnya disimpan di p.

    adrReservation q;

    p = nullptr;

    if (guest != nullptr && guest->firstReservation != nullptr) {
        if (guest->firstReservation->next == nullptr) {
            p = guest->firstReservation;
            guest->firstReservation = nullptr;
        } else {
            q = guest->firstReservation;

            while (q->next->next != nullptr) {
                q = q->next;
            }

            p = q->next;
            q->next = nullptr;
        }
    }
}

void searchReservation(adrGuest guest, string idReservation, adrReservation &p) {
    // I.S. : Guest dan IdReservation tersedia.
    // F.S. : p menunjuk Reservation yang dicari atau nullptr jika tidak ditemukan.

    p = nullptr;

    if (guest != nullptr) {
        p = guest->firstReservation;

        while (p != nullptr && p->info.IdReservation != idReservation) {
            p = p->next;
        }
    }
}

void updateReservation(adrReservation p, infotypeReservation x) {
    /* I.S. p menunjuk elemen Reservation yang akan diubah dan x berisi data Reservation baru. */
    /* F.S. Data Reservation pada p diperbarui sesuai atribut x, kecuali IdReservation tetap. */

    if (p != nullptr && x.totalGuest > 0 && x.totalPrice >= 0) {
        p->info.checkIn = x.checkIn;
        p->info.checkOut = x.checkOut;
        p->info.totalGuest = x.totalGuest;
        p->info.totalPrice = x.totalPrice;
        p->info.reservationStatus = x.reservationStatus;
    }
}

void showReservation(adrGuest guest) {
    // I.S. : Guest menunjuk elemen Guest yang valid.
    // F.S. : Seluruh Reservation milik Guest ditampilkan.

    adrReservation p;

    if (guest != nullptr) {
        p = guest->firstReservation;

        if (p == nullptr) {
            cout << "Guest belum memiliki Reservation." << endl;
        } else {
            while (p != nullptr) {
                cout << "ID Reservation     : " << p->info.IdReservation << endl;
                cout << "Check In           : " << p->info.checkIn << endl;
                cout << "Check Out          : " << p->info.checkOut << endl;
                cout << "Total Guest        : " << p->info.totalGuest << endl;
                cout << "Total Price        : " << p->info.totalPrice << endl;
                cout << "Reservation Status : " << p->info.reservationStatus << endl;

                if (p->room != nullptr) {
                    cout << "Room ID            : " << p->room->info.RoomID << endl;
                    cout << "Room Number        : " << p->room->info.RoomNumber << endl;
                } else {
                    cout << "Room               : Tidak terhubung" << endl;
                }

                cout << "-----------------------------------" << endl;

                p = p->next;
            }
        }
    } else {
        cout << "Guest tidak ditemukan." << endl;
    }
}

void deleteReservation(adrGuest guest, string idReservation) {
    // I.S. : Guest mungkin memiliki daftar Reservation dan tersedia ID Reservation yang akan dihapus.
    // F.S. : Reservation dengan ID yang sesuai dihapus dari daftar Guest jika ditemukan.

    adrReservation p = nullptr;
    adrReservation prec = nullptr;

    if (guest != nullptr) {
        p = guest->firstReservation;

        while (p != nullptr && p->info.IdReservation != idReservation) {
            prec = p;
            p = p->next;
        }

        if (p != nullptr) {
            if (prec == nullptr) {
                guest->firstReservation = p->next;
            } else {
                prec->next = p->next;
            }

            if (p->room != nullptr) {
                p->room->info.roomStatus = "Available";
            }

            delete p;
            cout << "Reservation berhasil dihapus.\n";
        } else {
            cout << "Reservation tidak ditemukan.\n";
        }
    }
}

void tambahReservation(ListGuest &LG, ListRoom &LR) {
    // I.S. : List Guest dan List Room mungkin kosong atau sudah berisi data.
    // F.S. : Reservation baru ditambahkan ke Guest dan status Room berubah menjadi Reserved jika seluruh data valid.

    infotypeReservation dataReservation;
    adrGuest pGuest;
    adrRoom pRoom;
    adrReservation pReservation;

    string idGuest;
    string roomID;
    int malam;

    cout << "\n===== TAMBAH RESERVATION =====\n";

    cout << "Masukkan ID Guest: ";
    cin >> idGuest;

    searchGuest(LG, idGuest, pGuest);

    if (pGuest == nullptr) {
        cout << "Guest tidak ditemukan!\n";
    } else {
        cout << "Masukkan ID Room: ";
        cin >> roomID;

        searchRoom(LR, roomID, pRoom);

        if (pRoom == nullptr) {
            cout << "Room tidak ditemukan!\n";
        } else if (pRoom->info.roomStatus != "Available") {
            cout << "Room sedang tidak tersedia!\n";
        } else {
            cout << "ID Reservation: ";
            cin >> dataReservation.IdReservation;

            if (!validIDReservation(dataReservation.IdReservation)) {
                cout << "ID Reservation tidak valid!\n";
            } else if (reservationIDExists(LG, dataReservation.IdReservation)) {
                cout << "ID Reservation sudah digunakan!\n";
            } else {
                cout << "Tanggal Check In (DD/MM/YYYY): ";
                cin >> dataReservation.checkIn;

                cout << "Tanggal Check Out (DD/MM/YYYY): ";
                cin >> dataReservation.checkOut;

                malam = hitungMalam(dataReservation.checkIn,
                                    dataReservation.checkOut);

                if (malam <= 0) {
                    cout << "Tanggal tidak valid atau Check Out harus setelah Check In!\n";
                } else {
                    cout << "Total Guest: ";
                    cin >> dataReservation.totalGuest;

                    if (dataReservation.totalGuest <= 0 ||
                        dataReservation.totalGuest > pRoom->info.capacity) {
                        cout << "Jumlah Guest tidak sesuai kapasitas Room!\n";
                    } else {
                        dataReservation.totalPrice = pRoom->info.price * malam;
                        dataReservation.reservationStatus = "Confirmed";

                        pReservation = createElement(dataReservation, pRoom);

                        if (pReservation != nullptr) {
                            insertLast(pGuest, pReservation);
                            pRoom->info.roomStatus = "Reserved";

                            cout << "\nReservation berhasil ditambahkan!\n";
                            cout << "Total Malam : " << malam << endl;
                            cout << "Total Harga : " << dataReservation.totalPrice << endl;
                        } else {
                            cout << "Reservation gagal ditambahkan!\n";
                        }
                    }
                }
            }
        }
    }
}

void tampilReservationByGuest(ListGuest LG) {
    // I.S. : List Guest mungkin kosong atau sudah berisi data Guest.
    // F.S. : Seluruh Reservation milik Guest yang dipilih ditampilkan.

    string idGuest;
    adrGuest pGuest;

    cout << "\n===== TAMPILKAN RESERVATION =====\n";
    cout << "Masukkan ID Guest: ";
    cin >> idGuest;

    searchGuest(LG, idGuest, pGuest);

    if (pGuest != nullptr) {
        cout << "\nNama Guest: " << pGuest->info.name << endl;
        showReservation(pGuest);
    } else {
        cout << "Guest tidak ditemukan!\n";
    }
}
