#include <iostream>
#include <string>
#include <limits>
#include "Classes.h"
#include "LinkedList.h"
#include "Stack.h"
#include "Queue.h"

using namespace std;

int getIntInput(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid number. Try again.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double getDoubleInput(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid amount. Try again.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string getLineInput(const string& prompt) {
    string line;
    cout << prompt;
    getline(cin, line);
    return line;
}

Hotel createHotel(bool promptId = true, int fixedId = 0) {
    int id = promptId ? getIntInput("Hotel ID: ") : fixedId;
    string name = getLineInput("Hotel Name: ");
    string city = getLineInput("City: ");
    int stars = getIntInput("Stars (1-5): ");
    return Hotel(id, name, city, stars);
}

Guest createGuest(bool promptId = true, int fixedId = 0) {
    int id = promptId ? getIntInput("Guest ID: ") : fixedId;
    string name = getLineInput("Guest Name: ");
    string phone = getLineInput("Phone: ");
    return Guest(id, name, phone);
}

Room createRoom(bool promptNo = true, int fixedNo = 0) {
    int no = promptNo ? getIntInput("Room No: ") : fixedNo;
    string type = getLineInput("Room Type: ");
    double price = getDoubleInput("Price: ");
    return Room(no, type, price);
}

Reservation createReservation(bool promptNo = true, int fixedNo = 0) {
    int no = promptNo ? getIntInput("Reservation No: ") : fixedNo;
    string hotelName = getLineInput("Hotel Name: ");
    string guestName = getLineInput("Guest Name: ");
    Reservation res(no, hotelName, guestName);

    int roomsCount = getIntInput("Number of rooms in reservation: ");
    for (int i = 0; i < roomsCount; i++) {
        cout << "Room " << (i + 1) << ":\n";
        Room r = createRoom(true);
        if (!res.addRoom(r)) break;
    }
    return res;
}

void linkReservationToHotel(HotelList& hotels, const Reservation& res) {
    int hotelId = getIntInput("Enter Hotel ID to attach reservation to hotel profile (0 to skip): ");
    if (hotelId == 0) return;

    Hotel* h = hotels.Find(hotelId);
    if (h != NULL) {
        if (h->addReservation(res)) {
            cout << "Reservation attached to hotel profile.\n";
        }
    } else {
        cout << "Hotel not found.\n";
    }
}

void handleLinkedList(HotelList& hotels, GuestList& guests, RoomList& rooms, ReservationList& reservations) {
    while (true) {
        cout << "\n--- Part 1: Linked List ---\n";
        cout << "1. Hotels\n2. Guests\n3. Rooms\n4. Reservations\n0. Back\n";
        int entity = getIntInput("Select entity: ");
        if (entity == 0) break;
        if (entity < 1 || entity > 4) {
            cout << "Invalid choice.\n";
            continue;
        }

        cout << "1. Display\n2. Insert\n3. Delete\n4. Modify\n5. Find\n";
        int op = getIntInput("Select operation: ");

        switch (entity) {
            case 1:
                if (op == 1) hotels.Display();
                else if (op == 2) {
                    if (hotels.Insert(createHotel())) cout << "Inserted.\n";
                } else if (op == 3) {
                    if (hotels.Delete(getIntInput("Hotel ID: "))) cout << "Deleted.\n";
                } else if (op == 4) {
                    int id = getIntInput("Hotel ID: ");
                    if (hotels.Find(id) != NULL) {
                        if (hotels.Modify(id, createHotel(false, id))) cout << "Modified.\n";
                    } else cout << "Not found.\n";
                } else if (op == 5) {
                    Hotel* h = hotels.Find(getIntInput("Hotel ID: "));
                    if (h != NULL) h->display();
                    else cout << "Not found.\n";
                } else cout << "Invalid operation.\n";
                break;

            case 2:
                if (op == 1) guests.Display();
                else if (op == 2) {
                    if (guests.Insert(createGuest())) cout << "Inserted.\n";
                } else if (op == 3) {
                    if (guests.Delete(getIntInput("Guest ID: "))) cout << "Deleted.\n";
                } else if (op == 4) {
                    int id = getIntInput("Guest ID: ");
                    if (guests.Find(id) != NULL) {
                        if (guests.Modify(id, createGuest(false, id))) cout << "Modified.\n";
                    } else cout << "Not found.\n";
                } else if (op == 5) {
                    Guest* g = guests.Find(getIntInput("Guest ID: "));
                    if (g != NULL) g->display();
                    else cout << "Not found.\n";
                } else cout << "Invalid operation.\n";
                break;

            case 3:
                if (op == 1) rooms.Display();
                else if (op == 2) {
                    if (rooms.Insert(createRoom())) cout << "Inserted.\n";
                } else if (op == 3) {
                    if (rooms.Delete(getIntInput("Room No: "))) cout << "Deleted.\n";
                } else if (op == 4) {
                    int no = getIntInput("Room No: ");
                    if (rooms.Find(no) != NULL) {
                        if (rooms.Modify(no, createRoom(false, no))) cout << "Modified.\n";
                    } else cout << "Not found.\n";
                } else if (op == 5) {
                    Room* r = rooms.Find(getIntInput("Room No: "));
                    if (r != NULL) r->display();
                    else cout << "Not found.\n";
                } else cout << "Invalid operation.\n";
                break;

            case 4:
                if (op == 1) reservations.Display();
                else if (op == 2) {
                    Reservation res = createReservation();
                    if (reservations.Insert(res)) {
                        cout << "Inserted.\n";
                        linkReservationToHotel(hotels, res);
                    }
                } else if (op == 3) {
                    if (reservations.Delete(getIntInput("Reservation No: "))) cout << "Deleted.\n";
                } else if (op == 4) {
                    int no = getIntInput("Reservation No: ");
                    if (reservations.Find(no) != NULL) {
                        if (reservations.Modify(no, createReservation(false, no))) cout << "Modified.\n";
                    } else cout << "Not found.\n";
                } else if (op == 5) {
                    Reservation* res = reservations.Find(getIntInput("Reservation No: "));
                    if (res != NULL) res->display();
                    else cout << "Not found.\n";
                } else cout << "Invalid operation.\n";
                break;
        }
    }
}

void handleStack(HotelStack& hotels, GuestStack& guests, RoomStack& rooms, ReservationStack& reservations) {
    while (true) {
        cout << "\n--- Part 2: Stack (LIFO) ---\n";
        cout << "1. Hotels\n2. Guests\n3. Rooms\n4. Reservations\n0. Back\n";
        int entity = getIntInput("Select entity: ");
        if (entity == 0) break;
        if (entity < 1 || entity > 4) {
            cout << "Invalid choice.\n";
            continue;
        }

        cout << "1. Display\n2. Push\n3. Pop\n4. Top\n";
        int op = getIntInput("Select operation: ");

        if (entity == 1) {
            if (op == 1) hotels.Display();
            else if (op == 2) { if (hotels.Push(createHotel())) cout << "Pushed.\n"; }
            else if (op == 3) {
                Hotel h;
                if (hotels.Pop(h)) { cout << "Popped:\n"; h.display(); }
            } else if (op == 4) {
                Hotel* h = hotels.Top();
                if (h != NULL) h->display();
                else cout << "Stack is empty.\n";
            } else cout << "Invalid operation.\n";
        } else if (entity == 2) {
            if (op == 1) guests.Display();
            else if (op == 2) { if (guests.Push(createGuest())) cout << "Pushed.\n"; }
            else if (op == 3) {
                Guest g;
                if (guests.Pop(g)) { cout << "Popped:\n"; g.display(); }
            } else if (op == 4) {
                Guest* g = guests.Top();
                if (g != NULL) g->display();
                else cout << "Stack is empty.\n";
            } else cout << "Invalid operation.\n";
        } else if (entity == 3) {
            if (op == 1) rooms.Display();
            else if (op == 2) { if (rooms.Push(createRoom())) cout << "Pushed.\n"; }
            else if (op == 3) {
                Room r;
                if (rooms.Pop(r)) { cout << "Popped:\n"; r.display(); }
            } else if (op == 4) {
                Room* r = rooms.Top();
                if (r != NULL) r->display();
                else cout << "Stack is empty.\n";
            } else cout << "Invalid operation.\n";
        } else if (entity == 4) {
            if (op == 1) reservations.Display();
            else if (op == 2) { if (reservations.Push(createReservation())) cout << "Pushed.\n"; }
            else if (op == 3) {
                Reservation res;
                if (reservations.Pop(res)) { cout << "Popped:\n"; res.display(); }
            } else if (op == 4) {
                Reservation* res = reservations.Top();
                if (res != NULL) res->display();
                else cout << "Stack is empty.\n";
            } else cout << "Invalid operation.\n";
        }
    }
}

void handleQueue(HotelQueue& hotels, GuestQueue& guests, RoomQueue& rooms, ReservationQueue& reservations) {
    while (true) {
        cout << "\n--- Part 3: Queue (FIFO) ---\n";
        cout << "1. Hotels\n2. Guests\n3. Rooms\n4. Reservations\n0. Back\n";
        int entity = getIntInput("Select entity: ");
        if (entity == 0) break;
        if (entity < 1 || entity > 4) {
            cout << "Invalid choice.\n";
            continue;
        }

        cout << "1. Display\n2. Enqueue\n3. Dequeue\n4. Modify\n5. Find\n";
        int op = getIntInput("Select operation: ");

        if (entity == 1) {
            if (op == 1) hotels.Display();
            else if (op == 2) { if (hotels.Enqueue(createHotel())) cout << "Enqueued.\n"; }
            else if (op == 3) {
                Hotel h;
                if (hotels.Dequeue(h)) { cout << "Dequeued:\n"; h.display(); }
            } else if (op == 4) {
                int id = getIntInput("Hotel ID: ");
                if (hotels.Find(id) != NULL) {
                    if (hotels.Modify(id, createHotel(false, id))) cout << "Modified.\n";
                } else cout << "Not found.\n";
            } else if (op == 5) {
                Hotel* h = hotels.Find(getIntInput("Hotel ID: "));
                if (h != NULL) h->display();
                else cout << "Not found.\n";
            } else cout << "Invalid operation.\n";
        } else if (entity == 2) {
            if (op == 1) guests.Display();
            else if (op == 2) { if (guests.Enqueue(createGuest())) cout << "Enqueued.\n"; }
            else if (op == 3) {
                Guest g;
                if (guests.Dequeue(g)) { cout << "Dequeued:\n"; g.display(); }
            } else if (op == 4) {
                int id = getIntInput("Guest ID: ");
                if (guests.Find(id) != NULL) {
                    if (guests.Modify(id, createGuest(false, id))) cout << "Modified.\n";
                } else cout << "Not found.\n";
            } else if (op == 5) {
                Guest* g = guests.Find(getIntInput("Guest ID: "));
                if (g != NULL) g->display();
                else cout << "Not found.\n";
            } else cout << "Invalid operation.\n";
        } else if (entity == 3) {
            if (op == 1) rooms.Display();
            else if (op == 2) { if (rooms.Enqueue(createRoom())) cout << "Enqueued.\n"; }
            else if (op == 3) {
                Room r;
                if (rooms.Dequeue(r)) { cout << "Dequeued:\n"; r.display(); }
            } else if (op == 4) {
                int no = getIntInput("Room No: ");
                if (rooms.Find(no) != NULL) {
                    if (rooms.Modify(no, createRoom(false, no))) cout << "Modified.\n";
                } else cout << "Not found.\n";
            } else if (op == 5) {
                Room* r = rooms.Find(getIntInput("Room No: "));
                if (r != NULL) r->display();
                else cout << "Not found.\n";
            } else cout << "Invalid operation.\n";
        } else if (entity == 4) {
            if (op == 1) reservations.Display();
            else if (op == 2) { if (reservations.Enqueue(createReservation())) cout << "Enqueued.\n"; }
            else if (op == 3) {
                Reservation res;
                if (reservations.Dequeue(res)) { cout << "Dequeued:\n"; res.display(); }
            } else if (op == 4) {
                int no = getIntInput("Reservation No: ");
                if (reservations.Find(no) != NULL) {
                    if (reservations.Modify(no, createReservation(false, no))) cout << "Modified.\n";
                } else cout << "Not found.\n";
            } else if (op == 5) {
                Reservation* res = reservations.Find(getIntInput("Reservation No: "));
                if (res != NULL) res->display();
                else cout << "Not found.\n";
            } else cout << "Invalid operation.\n";
        }
    }
}

void seedSampleData(
    HotelList& hList, GuestList& gList, RoomList& rList, ReservationList& resList,
    HotelStack& hStack, GuestStack& gStack, RoomStack& rStack, ReservationStack& resStack,
    HotelQueue& hQueue, GuestQueue& gQueue, RoomQueue& rQueue, ReservationQueue& resQueue
) {
    Hotel h1(1, "Al-Faisaliah Hotel", "Riyadh", 5);
    Hotel h2(2, "Park Hyatt", "Jeddah", 5);
    Guest g1(101, "Faisal", "0551234567");
    Room r1(101, "Deluxe Suite", 950.0);
    Room r2(102, "Standard Double", 450.0);

    Reservation res1(5001, "Al-Faisaliah Hotel", "Faisal");
    res1.addRoom(r1);
    h1.addReservation(res1);

    hList.Insert(h1);
    hList.Insert(h2);
    gList.Insert(g1);
    rList.Insert(r1);
    rList.Insert(r2);
    resList.Insert(res1);

    hStack.Push(h1);
    hStack.Push(h2);
    gStack.Push(g1);
    rStack.Push(r1);
    rStack.Push(r2);
    resStack.Push(res1);

    hQueue.Enqueue(h1);
    hQueue.Enqueue(h2);
    gQueue.Enqueue(g1);
    rQueue.Enqueue(r1);
    rQueue.Enqueue(r2);
    resQueue.Enqueue(res1);
}

int main() {
    HotelList hotelList;
    GuestList guestList;
    RoomList roomList;
    ReservationList reservationList;

    HotelStack hotelStack;
    GuestStack guestStack;
    RoomStack roomStack;
    ReservationStack reservationStack;

    HotelQueue hotelQueue;
    GuestQueue guestQueue;
    RoomQueue roomQueue;
    ReservationQueue reservationQueue;

    seedSampleData(
        hotelList, guestList, roomList, reservationList,
        hotelStack, guestStack, roomStack, reservationStack,
        hotelQueue, guestQueue, roomQueue, reservationQueue
    );

    while (true) {
        cout << "\n========================================\n";
        cout << " Hotel Reservation System (CS 231)\n";
        cout << "========================================\n";
        cout << "1. Part 1: Linked Lists\n";
        cout << "2. Part 2: Stacks\n";
        cout << "3. Part 3: Queues\n";
        cout << "0. Exit\n";

        int choice = getIntInput("Choose part: ");
        if (choice == 0) {
            cout << "Program closed.\n";
            break;
        } else if (choice == 1) {
            handleLinkedList(hotelList, guestList, roomList, reservationList);
        } else if (choice == 2) {
            handleStack(hotelStack, guestStack, roomStack, reservationStack);
        } else if (choice == 3) {
            handleQueue(hotelQueue, guestQueue, roomQueue, reservationQueue);
        } else {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}