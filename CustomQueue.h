#ifndef CUSTOMQUEUE_H
#define CUSTOMQUEUE_H

#include <string>
#include <iostream>
using namespace std;

class CustomQueue {
private:
    string* notificationsArr;
    int front;   
    int rear;    
    int capacity; 
    int size;   

    void resize();

public:
    CustomQueue(int cap = 10);
    // ~CustomQueue(); 

    void enqueue(string notification);
    string dequeue();
    bool isEmpty() const;
    bool isFull() const;
    void display() const;
};

#endif
