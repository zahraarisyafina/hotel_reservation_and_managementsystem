#include "reservation.h"
#include "guest.h"
#include "room.h"
bool validIDReservation(string id) {
    /* I.S. : String ID Reservation tersedia.
       F.S. : Mengembalikan false jika ID kosong atau diawali '-', selain itu mengembalikan true. */
    if (id == "" || id[0] == '-') {
        return false;
    }

    return true;
}

bool tahunKabisat(int tahun) {
    /* I.S. : Nilai tahun tersedia.
       F.S. : Mengembalikan true jika tahun kabisat, selain itu false. */
    return (tahun % 400 == 0 || (tahun % 4 == 0 && tahun % 100 != 0));
}

int jumlahHariDalamBulan(int bulan, int tahun) {
    /* I.S. : Nilai bulan dan tahun tersedia.
       F.S. : Mengembalikan jumlah hari pada bulan dan tahun tersebut. */
    if (bulan == 2) {
        if (tahunKabisat(tahun)) {
            return 29;
        } else {
            return 28;
        }
    } else if (bulan == 4 || bulan == 6 || bulan == 9 || bulan == 11) {
        return 30;
    } else {
        return 31;
    }
}

bool parsingTanggal(string tanggal, int &hari, int &bulan, int &tahun) {
    /* I.S. : String tanggal tersedia.
       F.S. : Mengembalikan true jika format DD/MM/YYYY valid serta mengisi hari, bulan, dan tahun. */
    bool valid = (tanggal.length() == 10 && tanggal[2] == '/' && tanggal[5] == '/');
    int i = 0;

    while (i < 10 && valid) {
        if (i != 2 && i != 5) {
            if (tanggal[i] < '0' || tanggal[i] > '9') {
                valid = false;
            }
        }
        i++;
    }
    if (valid) {
        hari = (tanggal[0] - '0') * 10 + (tanggal[1] - '0');
        bulan = (tanggal[3] - '0') * 10 + (tanggal[4] - '0');
        tahun = (tanggal[6] - '0') * 1000 + (tanggal[7] - '0') * 100 + (tanggal[8] - '0') * 10 + (tanggal[9] - '0');
        if (tahun < 1 || bulan < 1 || bulan > 12) {
            valid = false;
        } else if (hari < 1 || hari > jumlahHariDalamBulan(bulan, tahun)) {
            valid = false;
        }
    }

    return valid;
}

int tanggalKeHari(int hari, int bulan, int tahun) {
    /* I.S. : Nilai hari, bulan, dan tahun valid tersedia.
       F.S. : Mengembalikan total konversi tanggal tersebut ke dalam jumlah hari. */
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
    /* I.S. : String tanggal checkIn dan checkOut tersedia.
       F.S. : Mengembalikan selisih malam jika kedua tanggal valid dan checkOut setelah checkIn, selain itu 0. */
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
    /* I.S. : List Guest mungkin kosong atau berisi Reservation.
       F.S. : Mengembalikan true jika ID Reservation ditemukan, dan false jika tidak ditemukan. */

    adrGuest pGuest = LG.first;
    adrReservation pReservation;
    bool ditemukan = false;

    while (pGuest != nullptr && !ditemukan) {
        pReservation = pGuest->firstReservation;
        while (pReservation != nullptr && !ditemukan) {
            if (pReservation->info.IdReservation == id) {
                ditemukan = true;
            } else {
                pReservation = pReservation->next;
            }
        }
        pGuest = pGuest->next;
    }
    return ditemukan;
}

adrReservation createElement(infotypeReservation x, adrRoom room) {
    /*I.S. : Data Reservation x dan alamat Room tersedia.
      F.S. : Terbentuk elemen Reservation baru jika data valid atau nullptr jika tidak valid.*/

    adrReservation p = nullptr;

    if (validIDReservation(x.IdReservation) && x.totalGuest > 0 && x.totalPrice >= 0 && room != nullptr) {
        p = new ElmReservation;
        p->info = x;
        p->next = nullptr;
        p->room = room;
    }

    return p;
}


void insertFirst(adrGuest guest, adrReservation p) {
    /* I.S. : Guest menunjuk elemen Guest yang valid dan p menunjuk elemen Reservation yang akan ditambahkan.
       F.S. : Reservation p menjadi elemen pertama dalam daftar Reservation milik Guest.*/

    if (guest != nullptr && p != nullptr) {
        p->next = guest->firstReservation;
        guest->firstReservation = p;
    }
}

void deleteLast(adrGuest guest, adrReservation &p) {
    /*I.S. : Guest menunjuk elemen Guest yang valid.
      F.S. : Reservation terakhir dihapus dari daftar Guest dan alamatnya disimpan di p.*/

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
    /* I.S. : Guest dan IdReservation tersedia.
       F.S. : p menunjuk Reservation yang dicari atau nullptr jika tidak ditemukan.*/

    p = nullptr;
    if (guest != nullptr) {
        p = guest->firstReservation;
        while (p != nullptr && p->info.IdReservation != idReservation) {
            p = p->next;
        }
    }
}

void updateReservation(ListGuest LG) {
    /* I.S. : List Guest mungkin kosong atau sudah berisi Reservation.
       F.S. : Data Reservation diperbarui jika Guest dan Reservation ditemukan serta data yang dimasukkan valid.*/

    adrGuest pGuest;
    adrReservation pReservation;
    string idGuest;
    string idReservation;
    string checkIn;
    string checkOut;
    string status;
    int totalGuest;
    int malam;

    cout << "\n===== UPDATE RESERVATION =====\n";
    if (LG.first == nullptr) {
        cout << "List Guest kosong!\n";
    } else {
        cout << "Masukkan ID Guest: ";
        cin >> idGuest;
        searchGuest(LG, idGuest, pGuest);
        if (pGuest == nullptr) {
            cout << "Guest tidak ditemukan!\n";
        } else {
            cout << "Masukkan ID Reservation: ";
            cin >> idReservation;

            if (!validIDReservation(idReservation)) {
                cout << "ID Reservation tidak valid!\n";
            } else {
                searchReservation(pGuest, idReservation, pReservation);
                if (pReservation == nullptr) {
                    cout << "Reservation tidak ditemukan!\n";
                } else if (pReservation->room == nullptr) {
                    cout << "Room pada Reservation tidak terhubung!\n";
                } else {
                    cout << "\nData Reservation Saat Ini\n";
                    cout << "Check In           : " << pReservation->info.checkIn << endl;
                    cout << "Check Out          : " << pReservation->info.checkOut << endl;
                    cout << "Total Guest        : " << pReservation->info.totalGuest << endl;
                    cout << "Total Price        : " << pReservation->info.totalPrice << endl;
                    cout << "Reservation Status : " << pReservation->info.reservationStatus << endl;
                    cout << "\nMasukkan Check In Baru (DD/MM/YYYY): ";
                    cin >> checkIn;
                    cout << "Masukkan Check Out Baru (DD/MM/YYYY): ";
                    cin >> checkOut;
                    malam = hitungMalam(checkIn, checkOut);
                    if (malam <= 0) {
                        cout << "Tanggal tidak valid atau Check Out harus setelah Check In!\n";
                    } else {
                        cout << "Masukkan Total Guest Baru: ";
                        cin >> totalGuest;
                        if (totalGuest <= 0 || totalGuest > pReservation->room->info.capacity) {
                            cout << "Jumlah Guest tidak sesuai kapasitas Room!\n";
                        } else {
                            cout << "Masukkan Reservation Status Baru: ";
                            cin >> status;
                            pReservation->info.checkIn = checkIn;
                            pReservation->info.checkOut = checkOut;
                            pReservation->info.totalGuest = totalGuest;
                            pReservation->info.totalPrice = pReservation->room->info.price * malam;
                            pReservation->info.reservationStatus = status;
                            cout << "\nReservation berhasil diperbarui!\n";
                            cout << "Total Malam : " << malam << endl;
                            cout << "Total Harga : " << pReservation->info.totalPrice << endl;
                        }
                    }
                }
            }
        }
    }
}

void showReservation(adrGuest guest) {
    /* I.S. : Guest menunjuk elemen Guest yang valid.
       F.S. : Seluruh Reservation milik Guest ditampilkan. */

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
    /* I.S. : Guest mungkin memiliki daftar Reservation dan tersedia ID Reservation yang akan dihapus.
       F.S. : Reservation dengan ID yang sesuai dilepaskan dari daftar Guest jika ditemukan. */

    adrReservation p = nullptr;
    adrReservation prec = nullptr;

    if (guest != nullptr) {
        p = guest->firstReservation;
        while (p != nullptr && p->info.IdReservation != idReservation) {
            prec = p;
            p = p->next;
        }
        if (p != nullptr) {
            if (p->next == nullptr) {
                deleteLast(guest, p);
            } else if (prec == nullptr) {
                guest->firstReservation = p->next;
            } else {
                prec->next = p->next;
            }
            if (p->room != nullptr) {
                p->room->info.roomStatus = "Available";
            }
            cout << "Reservation berhasil dihapus!\n";
        } else {
            cout << "Reservation tidak ditemukan!\n";
        }
    } else {
        cout << "Guest tidak ditemukan!\n";
    }
}

void tambahReservation(ListGuest &LG, ListRoom &LR) {
    /* I.S. : List Guest dan List Room mungkin kosong atau sudah berisi data.
       F.S. : Reservation baru ditambahkan ke Guest dan status Room berubah menjadi Reserved jika seluruh data valid.*/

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
                malam = hitungMalam(dataReservation.checkIn, dataReservation.checkOut);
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
                            insertFirst(pGuest, pReservation);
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
    /*I.S. : List Guest mungkin kosong atau sudah berisi data Guest.
      F.S. : Seluruh Reservation milik Guest yang dipilih ditampilkan.*/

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

void hapusReservation(ListGuest &LG) {
    /* I.S. : List Guest mungkin kosong atau sudah berisi data.
       F.S. : Data Reservation dihapus dari Guest jika ID Guest dan ID Reservation ditemukan. */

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
}
