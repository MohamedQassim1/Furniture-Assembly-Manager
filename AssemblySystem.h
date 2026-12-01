#pragma once
#include <iosfwd>
#include "Models.h"
#include "BST.h"
#include "Queue.h"
#include "Stack.h"
#include "LinkedList.h"

// Role 1: Coordinates the data structures; the main menu calls this class.
class AssemblySystem {
public:
    // Register a request in the BST and the waiting Queue.
    bool addRequest(const Request& request);
    // Update an existing request while keeping records consistent.
    bool updateRequest(const Request& request);
    // Retrieve a request from the BST by ID.
    bool searchRequest(int id, Request& out) const;
    // Cancel a pending request and remove it from the waiting Queue.
    bool cancelRequest(int id);
    // Delete a request and clean up its dependent records.
    bool deleteRequest(int id);
    // Add a component associated with an existing request.
    bool addComponent(const Component& component);
    // Update a registered component.
    bool updateComponent(const Component& component);
    // Delete one component belonging to a request.
    bool removeComponent(int requestId, int componentId);
    // Retrieve a specific request component.
    bool searchComponent(int requestId, int componentId, Component& out) const;
    // Complete the oldest pending request only if its components are ready.
    bool completeNext(int& out);
    // Read the next pending request without processing it.
    bool peekNext(int& out) const;
    // Read the most recent completed request ID.
    bool peekLatestCompletion(int& out) const;
    // Remove an entry from completion history (not an undo operation).
    bool popCompletionHistory(int& out);
    // Show all requests in BST ID order.
    void showRequests(std::ostream& out) const;
    // Show the BST preorder traversal.
    void showPreorder(std::ostream& out) const;
    // Display pending request IDs.
    void showPending(std::ostream& out) const;
    // Display completed request history.
    void showHistory(std::ostream& out) const;
    // Display components belonging to one request.
    void showComponents(int id, std::ostream& out) const;
    // Show a sorted copy without changing request processing order.
    void showSortedRequests(std::ostream& out) const;
    // Show counts and empty-state information for the structures.
    void showSummary(std::ostream& out) const;

private:
    // The BST is the source of truth; other structures track workflow.
    BST requests;
    Queue pending;
    Stack completed;
    LinkedList components;
};
