#ifndef STACK_H
#define STACK_H

#include "LinkedList.h"

template <typename T>
class Stack {
private:
    struct OrderNode {
        int key;
        OrderNode* next;
        OrderNode(int k, OrderNode* nxt = NULL) : key(k), next(nxt) {}
    };

    LinkedList<T> backingList;
    OrderNode* topKey;
    int size;

    void clearOrder() {
        while (topKey != NULL) {
            OrderNode* temp = topKey;
            topKey = topKey->next;
            delete temp;
        }
        size = 0;
    }

    void copyOrder(const Stack<T>& other) {
        topKey = NULL;
        size = 0;
        OrderNode* tail = NULL;

        for (OrderNode* curr = other.topKey; curr != NULL; curr = curr->next) {
            OrderNode* node = new OrderNode(curr->key, NULL);
            if (topKey == NULL) {
                topKey = node;
                tail = node;
            } else {
                tail->next = node;
                tail = node;
            }
            size++;
        }
    }

public:
    Stack() : topKey(NULL), size(0) {}

    Stack(const Stack<T>& other) : backingList(other.backingList) {
        copyOrder(other);
    }

    Stack<T>& operator=(const Stack<T>& other) {
        if (this != &other) {
            clearOrder();
            backingList = other.backingList;
            copyOrder(other);
        }
        return *this;
    }

    ~Stack() {
        clearOrder();
    }

    bool isEmpty() const { return topKey == NULL; }
    int getCount() const { return size; }

    bool Push(const T& item) {
        if (!backingList.Insert(item)) {
            return false;
        }
        topKey = new OrderNode(getKey(item), topKey);
        size++;
        return true;
    }

    bool Pop(T& outItem) {
        if (isEmpty()) {
            cout << "Stack is empty.\n";
            return false;
        }

        int k = topKey->key;
        T* found = backingList.Find(k);
        if (found == NULL) {
            return false;
        }

        outItem = *found;
        backingList.Delete(k);

        OrderNode* temp = topKey;
        topKey = topKey->next;
        delete temp;
        size--;
        return true;
    }

    T* Top() {
        if (isEmpty()) return NULL;
        return backingList.Find(topKey->key);
    }

    void Display() const {
        if (isEmpty()) {
            cout << "Stack is empty.\n";
            return;
        }
        backingList.Display();
    }
};

typedef Stack<Room> RoomStack;
typedef Stack<Hotel> HotelStack;
typedef Stack<Guest> GuestStack;
typedef Stack<Reservation> ReservationStack;

#endif