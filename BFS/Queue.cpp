#include "Queue.h"

Queue::Queue(int size)
    : maxsize(size + 1), head(0), tail(0)
{
    data = new int[maxsize];
}

Queue::~Queue()
{
    delete[] data;
}

void Queue::enqueue(int x)
{
    if ((tail + 1) % maxsize == head)
    {
        cout << "오버플로우";
        exit(1);
    }
    data[tail] = x;
    tail = (tail + 1) % maxsize;
}

int Queue::dequeue()
{
    if (empty())
    {
        cout << "언더플로우";
        exit(1);
    }
    int x = data[head];
    head = (head + 1) % maxsize;
    return x;
}

bool Queue::empty()
{
    if (head == tail)
    {
        return true;
    }
    else
    {
        return false;
    }
}
