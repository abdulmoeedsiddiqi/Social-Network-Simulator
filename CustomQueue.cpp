#include "CustomQueue.h"
using namespace std;

CustomQueue::CustomQueue(int cap) : capacity(cap), front(0), rear(0), size(0) {
    if (capacity <= 0) {
        throw std::invalid_argument("Capacity must be greater than zero.");
    }
    notificationsArr = new string[capacity];
}

// CustomQueue::~CustomQueue() {
//     delete[] notificationsArr;
// }

void CustomQueue::resize() {
    cout << "Resizing queue to " << capacity * 2 << " capacity." << endl;
    capacity *= 2;
    string* newNotifications = new string[capacity];
    for (int i = 0; i < size; ++i) {
        newNotifications[i] = notificationsArr[(front + i) % capacity];
    }
    delete[] notificationsArr;
    notificationsArr = newNotifications;
    front = 0;
    rear = size;
    cout << "Resize completed. New capacity: " << capacity << endl;
}


void CustomQueue::enqueue(string notification) {
    if (isFull()) {
        resize();
    }
    notificationsArr[rear] = notification;
    rear = (rear + 1) % capacity; 
    ++size;
}

string CustomQueue::dequeue() {
    if (isEmpty()) {
        return "";
    }
    string notification = notificationsArr[front];
    front = (front + 1) % capacity;
    --size;
    return notification;
}

bool CustomQueue::isEmpty() const {
    return size == 0;
}

bool CustomQueue::isFull() const {
    return size == capacity;
}

void CustomQueue::display() const {
    if (isEmpty()) {
        cout << "No new notifications.\n";
        return;
    }
    cout << "Notifications:\n";
    for (int i = 0; i < size; ++i) {
        cout << "- " << notificationsArr[(front + i) % capacity] << endl;
    }
}

