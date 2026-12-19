#include "guest.h"
bool validIDGuest(string id) {
    /* I.S. : String ID Guest tersedia.
       F.S. : Mengembalikan false jika ID kosong atau diawali '-', selain itu mengembalikan true. */
    if (id == "" || id[0] == '-') {
        return false;
    }

    return true;
}

void createList(ListGuest &L) {
    /*I.S. : List Guest belum terdefinisi.
      F.S. : List Guest terbentuk dalam keadaan kosong.*/

    L.first = nullptr;
}

adrGuest createElement(infotypeGuest x) {
    /*I.S. : Data Guest x tersedia.
      F.S. : Terbentuk elemen Guest baru jika ID valid atau nullptr jika ID tidak valid.*/

    if (!validIDGuest(x.idGuest)) {
        return nullptr;
    }
    adrGuest p = new ElmGuest;
    p->info = x;
    p->next = nullptr;
    p->firstReservation = nullptr;

    return p;
}

void insertFirst(ListGuest &L, adrGuest p) {
    /*I.S. : List Guest mungkin kosong atau sudah berisi elemen dan tersedia elemen p.
      F.S. : Elemen p menjadi elemen pertama list.*/

    if (p != nullptr) {
        p->next = L.first;
        L.first = p;
    }
}

void deleteFirst(ListGuest &L, adrGuest &p) {
    /*I.S. : List Guest mungkin kosong atau sudah berisi elemen.
      F.S. : Elemen pertama terhapus dan alamatnya disimpan di p atau nullptr jika list kosong.*/

    p = nullptr;
    if (L.first != nullptr) {
        p = L.first;
        L.first = L.first->next;
        p->next = nullptr;
    }
}

void searchGuest(ListGuest L, string id, adrGuest &p) {
    /*I.S. : List Guest terdefinisi dan ID Guest tersedia.
      F.S. : p menunjuk elemen Guest yang dicari atau nullptr jika tidak ditemukan.*/

    p = L.first;
    while (p != nullptr && p->info.idGuest != id) {
        p = p->next;
    }
}

void updateGuest(ListGuest LG) {
    /*I.S. : List Guest mungkin kosong atau sudah berisi data Guest.
      F.S. : Nama dan nomor telepon Guest diperbarui jika ID ditemukan.*/

    adrGuest p;
    string id, name, phone;

    cout << "\n===== UPDATE GUEST =====\n";
    if (LG.first == nullptr) {
        cout << "List Guest kosong!\n";
    } else {
        cout << "Masukkan ID Guest yang ingin diubah: ";
        cin >> id;
        if (!validIDGuest(id)) {
            cout << "ID Guest tidak valid!\n";
        } else {
            searchGuest(LG, id, p);
            if (p == nullptr) {
                cout << "Guest tidak ditemukan!\n";
            } else {
                cout << "\nData Guest Saat Ini\n";
                cout << "Nama Guest    : " << p->info.name << endl;
                cout << "Nomor Telepon : " << p->info.phoneNumber << endl;
                cout << "\nMasukkan Nama Baru    : ";
                cin >> name;
                cout << "Masukkan Nomor Telepon Baru: ";
                cin >> phone;

                p->info.name = name;
                p->info.phoneNumber = phone;
                cout << "\nData Guest berhasil diperbarui!\n";
            }
        }
    }
}

void showGuest(ListGuest L) {
    /*I.S. : List Guest terdefinisi.
      F.S. : Seluruh data Guest ditampilkan atau pesan list kosong ditampilkan.*/

    adrGuest p = L.first;

    if (p == nullptr) {
        cout << "List Guest kosong." << endl;
    } else {
        while (p != nullptr) {
            cout << "ID Guest       : " << p->info.idGuest << endl;
            cout << "Nama Guest     : " << p->info.name << endl;
            cout << "Nomor Telepon  : " << p->info.phoneNumber << endl;
            cout << "-----------------------------" << endl;
            p = p->next;
        }
    }
}

void tambahGuest(ListGuest &LG) {
    /*I.S. : List Guest mungkin kosong atau sudah berisi data Guest.
      F.S. : Data Guest baru berhasil ditambahkan jika ID valid dan belum digunakan.*/

    infotypeGuest dataGuest;
    adrGuest p;

    cout << "\n===== TAMBAH GUEST =====\n";
    cout << "ID Guest      : ";
    cin >> dataGuest.idGuest;
    if (!validIDGuest(dataGuest.idGuest)) {
        cout << "ID Guest tidak valid!\n";
    } else {
        searchGuest(LG, dataGuest.idGuest, p);
        if (p != nullptr) {
            cout << "ID Guest sudah digunakan!\n";
        } else {
            cout << "Nama Guest    : ";
            cin >> dataGuest.name;
            cout << "Nomor Telepon : ";
            cin >> dataGuest.phoneNumber;
            p = createElement(dataGuest);
            if (p != nullptr) {
                insertFirst(LG, p);
                cout << "Guest berhasil ditambahkan!\n";
            } else {
                cout << "Guest gagal ditambahkan!\n";
            }
        }
    }
}

void cariGuestByID(ListGuest LG) {
    /*I.S. : List Guest mungkin kosong atau sudah berisi data Guest dan tersedia ID yang akan dicari.
      F.S. : Data Guest ditampilkan jika ditemukan atau pesan tidak ditemukan ditampilkan.*/

    string id;
    adrGuest p;

    cout << "\n===== CARI GUEST BERDASARKAN ID =====\n";
    cout << "Masukkan ID Guest: ";
    cin >> id;
    searchGuest(LG, id, p);
    if (p != nullptr) {
        cout << "\nData Guest Ditemukan\n";
        cout << "ID Guest      : " << p->info.idGuest << endl;
        cout << "Nama Guest    : " << p->info.name << endl;
        cout << "Nomor Telepon : " << p->info.phoneNumber << endl;
    } else {
        cout << "Guest tidak ditemukan!\n";
    }
}

void cariGuestByName(ListGuest LG) {
    /*I.S. : List Guest mungkin kosong atau sudah berisi data Guest dan tersedia nama yang akan dicari.
      F.S. : Data Guest dengan nama yang sesuai ditampilkan atau pesan tidak ditemukan ditampilkan.*/

    string nama;
    adrGuest p;
    bool ditemukan = false;

    cout << "\n===== CARI GUEST BERDASARKAN NAMA =====\n";
    cout << "Masukkan Nama Guest: ";
    cin >> nama;

    p = LG.first;

    while (p != nullptr) {
        if (p->info.name == nama) {
            cout << "\nData Guest Ditemukan\n";
            cout << "ID Guest      : " << p->info.idGuest << endl;
            cout << "Nama Guest    : " << p->info.name << endl;
            cout << "Nomor Telepon : " << p->info.phoneNumber << endl;
            cout << "-----------------------------" << endl;
            ditemukan = true;
        }
        p = p->next;
    }
    if (!ditemukan) {
        cout << "Guest tidak ditemukan!\n";
    }
}

void urutGuestAscending(ListGuest &LG) {
    /* I.S. : List Guest mungkin kosong atau sudah berisi elemen Guest.
       F.S. : Elemen Guest terurut berdasarkan nama secara ascending (A-Z). */
    adrGuest p, q, minNode;
    infotypeGuest tempInfo;
    adrReservation tempReservation;

    if (LG.first == nullptr) {
        cout << "List Guest kosong.\n";
    } else {
        p = LG.first;
        while (p != nullptr) {
            minNode = p;
            q = p->next;
            while (q != nullptr) {
                if (q->info.name < minNode->info.name) {
                    minNode = q;
                }
                q = q->next;
            }
            if (minNode != p) {
                tempInfo = p->info;
                p->info = minNode->info;
                minNode->info = tempInfo;
                tempReservation = p->firstReservation;
                p->firstReservation = minNode->firstReservation;
                minNode->firstReservation = tempReservation;
            }
            p = p->next;
        }
        cout << "\n===== GUEST ASCENDING =====\n";
        showGuest(LG);
    }
}

void urutGuestDescending(ListGuest &LG) {
    /* I.S. : List Guest mungkin kosong atau sudah berisi elemen Guest.
       F.S. : Elemen Guest terurut berdasarkan nama secara descending (Z-A). */
    adrGuest p, q, maxNode;
    infotypeGuest tempInfo;
    adrReservation tempReservation;

    if (LG.first == nullptr) {
        cout << "List Guest kosong.\n";
    } else {
        p = LG.first;
        while (p != nullptr) {
            maxNode = p;
            q = p->next;
            while (q != nullptr) {
                if (q->info.name > maxNode->info.name) {
                    maxNode = q;
                }
                q = q->next;
            }
            if (maxNode != p) {
                tempInfo = p->info;
                p->info = maxNode->info;
                maxNode->info = tempInfo;
                tempReservation = p->firstReservation;
                p->firstReservation = maxNode->firstReservation;
                maxNode->firstReservation = tempReservation;
            }
            p = p->next;
        }
        cout << "\n===== GUEST DESCENDING =====\n";
        showGuest(LG);
    }
}
