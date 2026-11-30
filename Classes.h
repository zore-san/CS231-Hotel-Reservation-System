#ifndef CLASSES_H
#define CLASSES_H

#include <iostream>
#include <string>

using namespace std;

const int MAX_ROOMS_PER_RES = 10;
const int MAX_RES_PER_HOTEL = 50;

class Guest {
private:
    int ID;
    string Name;
    string Phone;

public:
    Guest() : ID(0), Name(""), Phone("") {}
    Guest(int id, string name, string phone)
        : ID(id), Name(name), Phone(phone) {}

    int getID() const { return ID; }
    string getName() const { return Name; }
    string getPhone() const { return Phone; }

    void setID(int id) { ID = id; }
    void setName(string name) { Name = name; }
    void setPhone(string phone) { Phone = phone; }

    void display() const {
        cout << "Guest ID: " << ID
             << " | Name: " << Name
             << " | Phone: " << Phone << endl;
    }
};

class Room {
private:
    int RoomNo;
    string Type;
    double Price;

public:
    Room() : RoomNo(0), Type(""), Price(0.0) {}
    Room(int roomNo, string type, double price)
        : RoomNo(roomNo), Type(type), Price(price) {}

    int getRoomNo() const { return RoomNo; }
    string getType() const { return Type; }
    double getPrice() const { return Price; }

    void setRoomNo(int roomNo) { RoomNo = roomNo; }
    void setType(string type) { Type = type; }
    void setPrice(double price) { Price = price; }

    void display() const {
        cout << "Room No: " << RoomNo
             << " | Type: " << Type
             << " | Price: " << Price << endl;
    }
};

class Reservation {
private:
    int ReservationNo;
    Room RoomList[MAX_ROOMS_PER_RES];
    int roomCount;
    string HotelName;
    string GuestName;

public:
    Reservation()
        : ReservationNo(0), roomCount(0), HotelName(""), GuestName("") {}

    Reservation(int resNo, string hotelName, string guestName)
        : ReservationNo(resNo), roomCount(0), HotelName(hotelName), GuestName(guestName) {}

    int getReservationNo() const { return ReservationNo; }
    int getRoomCount() const { return roomCount; }
    string getHotelName() const { return HotelName; }
    string getGuestName() const { return GuestName; }

    Room* getRoomList() { return RoomList; }
    const Room* getRoomList() const { return RoomList; }

    Room getRoom(int index) const {
        if (index < 0 || index >= roomCount) return Room();
        return RoomList[index];
    }

    void setReservationNo(int resNo) { ReservationNo = resNo; }
    void setHotelName(string hotelName) { HotelName = hotelName; }
    void setGuestName(string guestName) { GuestName = guestName; }

    void setRoomList(Room rooms[], int count) {
        if (rooms == NULL || count <= 0) {
            roomCount = 0;
            return;
        }
        if (count > MAX_ROOMS_PER_RES) count = MAX_ROOMS_PER_RES;
        for (int i = 0; i < count; i++) {
            RoomList[i] = rooms[i];
        }
        roomCount = count;
    }

    bool addRoom(const Room& room) {
        if (roomCount >= MAX_ROOMS_PER_RES) {
            cout << "Cannot add more rooms to this reservation.\n";
            return false;
        }
        RoomList[roomCount++] = room;
        return true;
    }

    void display() const {
        cout << "Reservation No: " << ReservationNo
             << " | Hotel: " << HotelName
             << " | Guest: " << GuestName << endl;
        if (roomCount == 0) {
            cout << "  No rooms assigned.\n";
        } else {
            for (int i = 0; i < roomCount; i++) {
                cout << "  ";
                RoomList[i].display();
            }
        }
    }
};

class Hotel {
private:
    int ID;
    string Name;
    string City;
    int Stars;
    Reservation ReservationList[MAX_RES_PER_HOTEL];
    int reservationCount;

public:
    Hotel()
        : ID(0), Name(""), City(""), Stars(0), reservationCount(0) {}

    Hotel(int id, string name, string city, int stars)
        : ID(id), Name(name), City(city), Stars(stars), reservationCount(0) {}

    int getID() const { return ID; }
    string getName() const { return Name; }
    string getCity() const { return City; }
    int getStars() const { return Stars; }
    int getReservationCount() const { return reservationCount; }

    Reservation* getReservationList() { return ReservationList; }
    const Reservation* getReservationList() const { return ReservationList; }

    Reservation getReservation(int index) const {
        if (index < 0 || index >= reservationCount) return Reservation();
        return ReservationList[index];
    }

    void setID(int id) { ID = id; }
    void setName(string name) { Name = name; }
    void setCity(string city) { City = city; }
    void setStars(int stars) { Stars = stars; }

    bool addReservation(const Reservation& res) {
        if (reservationCount >= MAX_RES_PER_HOTEL) {
            cout << "Hotel reservation list is full.\n";
            return false;
        }
        ReservationList[reservationCount++] = res;
        return true;
    }

    void display() const {
        cout << "=== Hotel Profile ===\n";
        cout << "ID: " << ID
             << " | Name: " << Name
             << " | City: " << City
             << " | Stars: " << Stars << endl;
        cout << "Reservations (" << reservationCount << "):\n";
        if (reservationCount == 0) {
            cout << "  No reservations for this hotel.\n";
        } else {
            for (int i = 0; i < reservationCount; i++) {
                cout << "  ";
                ReservationList[i].display();
            }
        }
    }
};

inline int getKey(const Guest& g) { return g.getID(); }
inline int getKey(const Room& r) { return r.getRoomNo(); }
inline int getKey(const Reservation& res) { return res.getReservationNo(); }
inline int getKey(const Hotel& h) { return h.getID(); }

#endif