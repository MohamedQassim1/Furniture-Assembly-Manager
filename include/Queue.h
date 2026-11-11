#ifndef QUEUE_H
#define QUEUE_H
<<<<<<< HEAD

#include "FurnitureRequest.h"

// MEMBER 3: Implement Queue AND Algorithms in this file only.
// Queue stores request IDs (not full FurnitureRequest objects).
class Queue {
private:
    int* items;
    int capacity;
    int frontIndex;
    int rearIndex;
    int count;

public:
    explicit Queue(int capacity = 100);
    ~Queue();

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    bool enqueue(int requestId);
    bool dequeue(int& requestId);
    bool front(int& requestId) const;
    bool isEmpty() const;
    bool isFull() const;
    int size() const;
    void display() const;
};

class Algorithms {
public:
    static FurnitureRequest* linearSearch(
        FurnitureRequest** requests, int size, int requestId);

    static void insertionSortByQuantity(
        FurnitureRequest** requests, int size);
};

// Add Queue and Algorithms method implementations below, in this same file.

=======
#include <iostream>
class Queue {int* items;int capacity,frontIndex,rearIndex,count;
public:
 explicit Queue(int c=100):items(new int[c>0?c:100]),capacity(c>0?c:100),frontIndex(0),rearIndex(-1),count(0){}
 ~Queue(){delete[] items;} Queue(const Queue&)=delete;Queue& operator=(const Queue&)=delete;
 bool enqueue(int id){if(isFull())return false;rearIndex=(rearIndex+1)%capacity;items[rearIndex]=id;++count;return true;}
 bool dequeue(int& id){if(isEmpty())return false;id=items[frontIndex];frontIndex=(frontIndex+1)%capacity;--count;if(!count){frontIndex=0;rearIndex=-1;}return true;}
 bool front(int& id)const{if(isEmpty())return false;id=items[frontIndex];return true;}
 bool isEmpty()const{return count==0;}bool isFull()const{return count==capacity;}int size()const{return count;}
 void display()const{for(int i=0;i<count;++i)std::cout<<items[(frontIndex+i)%capacity]<<' ';std::cout<<'\n';}
};
>>>>>>> origin/main
#endif
