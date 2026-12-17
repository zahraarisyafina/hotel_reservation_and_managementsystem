#ifndef GUEST_H_INCLUDED
#define GUEST_H_INCLUDED

#include <iostream>
#include "room.h"
#include "reservation.h"

using namespace std;

struct Guest {
    string idGuest;
    string name;
    string phoneNumber;
};

typedef struct Guest infotypeGuest;
typedef struct ElmGuest* adrGuest;
typedef struct ElmReservation* adrReservation;

struct ElmGuest {
    infotypeGuest info;
    adrGuest next;
    adrReservation firstReservation;
};

struct ListGuest {
    adrGuest first;
};

void createList(ListGuest &L);
adrGuest createElement(infotypeGuest x);
void insertFirst(ListGuest &L, adrGuest p);
void deleteFirst(ListGuest &L, adrGuest &p);
void searchGuest(ListGuest L, string id, adrGuest &p);
void updateGuest(adrGuest p, string name, string phone);
void showGuest(ListGuest L);
void tambahGuest(ListGuest &LG);
void cariGuestByID(ListGuest LG);
void cariGuestByName(ListGuest LG);
void urutGuestAscending(ListGuest LG);
void urutGuestDescending(ListGuest LG);

#endif // GUEST_H_INCLUDED
