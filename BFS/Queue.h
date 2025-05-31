#pragma once

#include <iostream>
using namespace std;

//Queue Å¬·¡½º
class Queue
{
private:
    int* data;
    int  maxsize;
    int  head;
    int  tail;

public:
    Queue(int size);
    ~Queue();

    void enqueue(int x);
    int  dequeue();
    bool empty();
};


