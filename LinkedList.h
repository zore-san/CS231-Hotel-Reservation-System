#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "Classes.h"

template <typename T>
struct LLNode {
    T data;
    LLNode<T>* next;

    LLNode(const T& val) : data(val), next(NULL) {}
};

template <typename T>
class LinkedList {
private:
    LLNode<T>* head;
    int count;

    void clearList() {
        while (head != NULL) {
            LLNode<T>* temp = head;
            head = head->next;
            delete temp;
        }
        count = 0;
    }

    void copyList(const LinkedList<T>& other) {
        head = NULL;
        count = 0;
        LLNode<T>* tail = NULL;

        for (LLNode<T>* curr = other.head; curr != NULL; curr = curr->next) {
            LLNode<T>* node = new LLNode<T>(curr->data);
            if (head == NULL) {
                head = node;
                tail = node;
            } else {
                tail->next = node;
                tail = node;
            }
            count++;
        }
    }

public:
    LinkedList() : head(NULL), count(0) {}

    LinkedList(const LinkedList<T>& other) {
        copyList(other);
    }

    LinkedList<T>& operator=(const LinkedList<T>& other) {
        if (this != &other) {
            clearList();
            copyList(other);
        }
        return *this;
    }

    ~LinkedList() {
        clearList();
    }

    bool isEmpty() const { return head == NULL; }
    int getCount() const { return count; }

    T* Find(int key) {
        LLNode<T>* curr = head;
        while (curr != NULL) {
            if (getKey(curr->data) == key) {
                return &(curr->data);
            }
            curr = curr->next;
        }
        return NULL;
    }

    bool Insert(const T& item) {
        int key = getKey(item);
        if (Find(key) != NULL) {
            cout << "Record with key " << key << " already exists.\n";
            return false;
        }

        LLNode<T>* node = new LLNode<T>(item);
        if (head == NULL) {
            head = node;
        } else {
            LLNode<T>* curr = head;
            while (curr->next != NULL) {
                curr = curr->next;
            }
            curr->next = node;
        }
        count++;
        return true;
    }

    bool Delete(int key) {
        LLNode<T>* curr = head;
        LLNode<T>* prev = NULL;

        while (curr != NULL && getKey(curr->data) != key) {
            prev = curr;
            curr = curr->next;
        }

        if (curr == NULL) {
            cout << "Record with key " << key << " not found.\n";
            return false;
        }

        if (prev == NULL) {
            head = curr->next;
        } else {
            prev->next = curr->next;
        }

        delete curr;
        count--;
        return true;
    }

    bool Modify(int key, const T& newItem) {
        T* target = Find(key);
        if (target == NULL) {
            cout << "Record with key " << key << " not found.\n";
            return false;
        }

        int newKey = getKey(newItem);
        if (newKey != key && Find(newKey) != NULL) {
            cout << "Another record with key " << newKey << " already exists.\n";
            return false;
        }

        *target = newItem;
        return true;
    }

    void Display() const {
        if (head == NULL) {
            cout << "List is empty.\n";
            return;
        }
        for (LLNode<T>* curr = head; curr != NULL; curr = curr->next) {
            curr->data.display();
        }
    }
};

typedef LinkedList<Room> RoomList;
typedef LinkedList<Hotel> HotelList;
typedef LinkedList<Guest> GuestList;
typedef LinkedList<Reservation> ReservationList;

#endif