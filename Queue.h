#ifndef QUEUE_H
#define QUEUE_H

#include "LinkedList.h"

template <typename T>
class Queue {
private:
    struct QNode {
        T data;
        QNode* next;
        QNode(const T& val) : data(val), next(NULL) {}
    };

    QNode* frontPtr;
    QNode* rearPtr;
    int count;

    void clearQueue() {
        while (frontPtr != NULL) {
            QNode* temp = frontPtr;
            frontPtr = frontPtr->next;
            delete temp;
        }
        rearPtr = NULL;
        count = 0;
    }

    void copyQueue(const Queue<T>& other) {
        frontPtr = NULL;
        rearPtr = NULL;
        count = 0;

        for (QNode* curr = other.frontPtr; curr != NULL; curr = curr->next) {
            Enqueue(curr->data);
        }
    }

public:
    Queue() : frontPtr(NULL), rearPtr(NULL), count(0) {}

    Queue(const Queue<T>& other) {
        copyQueue(other);
    }

    Queue<T>& operator=(const Queue<T>& other) {
        if (this != &other) {
            clearQueue();
            copyQueue(other);
        }
        return *this;
    }

    ~Queue() {
        clearQueue();
    }

    bool isEmpty() const { return frontPtr == NULL; }
    int getCount() const { return count; }

    T* Front() {
        if (isEmpty()) return NULL;
        return &(frontPtr->data);
    }

    bool Enqueue(const T& item) {
        int key = getKey(item);
        if (Find(key) != NULL) {
            cout << "Record with key " << key << " already exists in queue.\n";
            return false;
        }

        QNode* node = new QNode(item);
        if (rearPtr == NULL) {
            frontPtr = node;
            rearPtr = node;
        } else {
            rearPtr->next = node;
            rearPtr = node;
        }
        count++;
        return true;
    }

    bool Dequeue(T& outItem) {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return false;
        }

        QNode* temp = frontPtr;
        outItem = temp->data;
        frontPtr = frontPtr->next;
        if (frontPtr == NULL) {
            rearPtr = NULL;
        }
        delete temp;
        count--;
        return true;
    }

    T* Find(int key) {
        for (QNode* curr = frontPtr; curr != NULL; curr = curr->next) {
            if (getKey(curr->data) == key) {
                return &(curr->data);
            }
        }
        return NULL;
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
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }
        for (QNode* curr = frontPtr; curr != NULL; curr = curr->next) {
            curr->data.display();
        }
    }
};

typedef Queue<Room> RoomQueue;
typedef Queue<Hotel> HotelQueue;
typedef Queue<Guest> GuestQueue;
typedef Queue<Reservation> ReservationQueue;

#endif