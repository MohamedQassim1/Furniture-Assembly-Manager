// Owner: System Integration. Keep public signatures unchanged.
#pragma once
#include <iosfwd>
#include "Models.h"
#include "BST.h"
#include "Queue.h"
#include "Stack.h"
#include "LinkedList.h"

class AssemblySystem {
public:
    bool addRequest(const Request& request);
    bool updateRequest(const Request& request);
    bool searchRequest(int id, Request& out) const;
    bool cancelRequest(int id);
    bool deleteRequest(int id);
    bool addComponent(const Component& component);
    bool updateComponent(const Component& component);
    bool removeComponent(int requestId, int componentId);
    bool searchComponent(int requestId, int componentId,
                         Component& out) const;
    bool completeNext(int& out);
    bool peekNext(int& out) const;
    bool peekLatestCompletion(int& out) const;
    bool popCompletionHistory(int& out);
    void showRequests(std::ostream& out) const;
    void showPreorder(std::ostream& out) const;
    void showPending(std::ostream& out) const;
    void showHistory(std::ostream& out) const;
    void showComponents(int id, std::ostream& out) const;
    void showSortedRequests(std::ostream& out) const;
    void showSummary(std::ostream& out) const;
private:
    BST requests;
    Queue pending;
    Stack completed;
    LinkedList components;
};
