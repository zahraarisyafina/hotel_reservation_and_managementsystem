#ifndef ROOM_H_INCLUDED
#define ROOM_H_INCLUDED

#include <iostream>

using namespace std;

struct BSTRoom;
struct ListGuest;

struct Room {
    string RoomID;
    string RoomNumber;
    string roomType;
    float price;
    int capacity;
    string roomStatus;
};

typedef struct Room infotypeRoom;
typedef struct ElmRoom* adrRoom;

struct ElmRoom {
    infotypeRoom info;
    adrRoom next;
};

struct ListRoom {
    adrRoom first;
};

void createList(ListRoom &L);
adrRoom createElement(infotypeRoom x);
void insertLast(ListRoom &L, adrRoom p);
void deleteAfter(ListRoom &L, adrRoom prec, adrRoom &p);
void searchRoom(ListRoom L, string roomID, adrRoom &p);
void updateRoom(ListRoom LR);
void showRoom(ListRoom L);
void tambahRoom(ListRoom &LR, BSTRoom &treeRoom);
void cariRoomByID(ListRoom LR);
void deleteRoom(ListRoom &LR, BSTRoom &treeRoom, ListGuest &LG);
void showRoomTermurahTermahal(ListRoom L);

#endif // ROOM_H_INCLUDED
