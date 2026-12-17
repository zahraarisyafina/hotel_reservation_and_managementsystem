
#ifndef RESERVATION_H_INCLUDED
#define RESERVATION_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;


struct ElmGuest;
typedef struct ElmGuest* adrGuest;

struct ElmRoom;
typedef struct ElmRoom* adrRoom;

struct ListGuest;
struct ListRoom;

struct Reservation {
    string IdReservation;
    string checkIn;
    string checkOut;
    int totalGuest;
    float totalPrice;
    string reservationStatus;
};

typedef struct Reservation infotypeReservation;
typedef struct ElmReservation* adrReservation;

struct ElmReservation {
    infotypeReservation info;
    adrReservation next;
    adrRoom room;
};

adrReservation createElement(infotypeReservation x, adrRoom room);
void insertLast(adrGuest guest, adrReservation p);
void deleteLast(adrGuest guest, adrReservation &p);
void searchReservation(adrGuest guest, string idReservation, adrReservation &p);
void updateReservation(adrReservation p, infotypeReservation x);
void deleteReservation(adrGuest guest, string idReservation);
void showReservation(adrGuest guest);
void tambahReservation(ListGuest &LG, ListRoom &LR);
void tampilReservationByGuest(ListGuest LG);

#endif // RESERVATION_H_INCLUDED
