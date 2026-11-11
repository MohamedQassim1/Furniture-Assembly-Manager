#ifndef STACK_H
#define STACK_H
#include "FurnitureRequest.h"
<<<<<<< HEAD

// MEMBER 2: Implement this entire class in this file only.
// Stack stores before/after snapshots for the supported Undo operation.
struct UndoAction {
    FurnitureRequest before;
    FurnitureRequest after;
};

class Stack {
private:
    struct Node {
        UndoAction action;
        Node* next;
        explicit Node(const UndoAction& value) : action(value), next(nullptr) {}
    };

    Node* topNode;
    int count;

public:
    Stack();
    ~Stack();

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    bool push(const UndoAction& action);
    bool pop(UndoAction& action);
    bool peek(UndoAction& action) const;
    bool isEmpty() const;
    int size() const;
    void display() const;
};

// Add all Stack method implementations below, inside this same file.

=======
#include <iostream>
struct UndoAction { FurnitureRequest before; FurnitureRequest after; };
class Stack {
 struct Node { UndoAction action; Node* next; Node(const UndoAction& a):action(a),next(nullptr){} };
 Node* topNode; int count;
public:
 Stack():topNode(nullptr),count(0){} ~Stack(){UndoAction a;while(pop(a)){}}
 Stack(const Stack&)=delete; Stack& operator=(const Stack&)=delete;
 bool push(const UndoAction& a){Node* n=new(std::nothrow) Node(a);if(!n)return false;n->next=topNode;topNode=n;++count;return true;}
 bool pop(UndoAction& a){if(!topNode)return false;Node* n=topNode;a=n->action;topNode=n->next;delete n;--count;return true;}
 bool peek(UndoAction& a)const{if(!topNode)return false;a=topNode->action;return true;}
 bool isEmpty()const{return !topNode;} int size()const{return count;}
 void display()const{for(Node*n=topNode;n;n=n->next)std::cout<<n->action.after.requestId<<" ";std::cout<<'\n';}
};
>>>>>>> origin/main
#endif
