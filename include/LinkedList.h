#ifndef LINKED_LIST_H
#define LINKED_LIST_H
#include "FurnitureRequest.h"
<<<<<<< HEAD

// MEMBER 4: Implement this entire class in this file only.
// LinkedList owns the FurnitureRequest records.
class LinkedList {
private:
    struct Node {
        FurnitureRequest data;
        Node* next;
        explicit Node(const FurnitureRequest& request) : data(request), next(nullptr) {}
    };

    Node* head;
    int count;

public:
    LinkedList();
    ~LinkedList();

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    bool insert(const FurnitureRequest& request);
    bool remove(int requestId);
    FurnitureRequest* search(int requestId);
    bool update(const FurnitureRequest& request);
    void display() const;
    int size() const;
    bool isEmpty() const;
    int countByStatus(RequestStatus status) const;
    int copyToArray(FurnitureRequest** destination, int capacity) const;
};

// Add all LinkedList method implementations below, in this same file.

=======
#include <iostream>
class LinkedList {struct Node{FurnitureRequest data;Node*next;Node(const FurnitureRequest&r):data(r),next(nullptr){}};Node*head;int count;
public:
 LinkedList():head(nullptr),count(0){}~LinkedList(){while(head){Node*t=head;head=head->next;delete t;}}
 LinkedList(const LinkedList&)=delete;LinkedList&operator=(const LinkedList&)=delete;
 bool insert(const FurnitureRequest&r){if(search(r.requestId))return false;Node*n=new(std::nothrow)Node(r);if(!n)return false;if(!head)head=n;else{Node*p=head;while(p->next)p=p->next;p->next=n;}++count;return true;}
 bool remove(int id){Node*p=head,*prev=nullptr;while(p&&p->data.requestId!=id){prev=p;p=p->next;}if(!p)return false;if(prev)prev->next=p->next;else head=p->next;delete p;--count;return true;}
 FurnitureRequest*search(int id){for(Node*p=head;p;p=p->next)if(p->data.requestId==id)return &p->data;return nullptr;}
 bool update(const FurnitureRequest&r){auto*p=search(r.requestId);if(!p)return false;auto status=p->status;*p=r;p->status=status;return true;}
 void display()const{if(!head){std::cout<<"No requests found.\n";return;}for(Node*p=head;p;p=p->next)std::cout<<"ID: "<<p->data.requestId<<" | "<<p->data.customerName<<" | "<<p->data.furnitureType<<" | Qty: "<<p->data.quantity<<" | "<<requestStatusToString(p->data.status)<<'\n';}
 int size()const{return count;}bool isEmpty()const{return !head;}
 int countByStatus(RequestStatus s)const{int n=0;for(Node*p=head;p;p=p->next)if(p->data.status==s)++n;return n;}
 int copyToArray(FurnitureRequest**a,int cap)const{if(!a||cap<=0)return 0;int n=0;for(Node*p=head;p&&n<cap;p=p->next)a[n++]=const_cast<FurnitureRequest*>(&p->data);return n;}
};
>>>>>>> origin/main
#endif
