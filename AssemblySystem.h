#pragma once
#include "Models.h"
#include "BST.h"
#include "Queue.h"
#include "Stack.h"
#include "LinkedList.h"
#include "Sorting.h"
#include <memory>
#include <stdexcept>

class AssemblySystem {
private:
    BST requests;
    Queue pending;
    Stack completed;
    LinkedList components;

    static bool validRequest(const Request& r) {
        return r.id > 0 && !r.customerName.empty() &&
               r.customerName.size() <= 100 && !r.furnitureName.empty() &&
               r.furnitureName.size() <= 100 &&
               r.estimatedMinutes >= 1 && r.estimatedMinutes <= 1440;
    }

    static void require(bool success) {
        if (!success) throw std::logic_error("Internal data inconsistency.");
    }

    bool isPending(int id) const {
        Request r;
        return requests.search(id, r) && r.status == Status::Pending;
    }

public:
    bool addRequest(const Request& request) {
        Request r = request;
        r.customerName = trimName(r.customerName);
        r.furnitureName = trimName(r.furnitureName);
        if (!validRequest(r) || r.status != Status::Pending) return false;
        if (!requests.insert(r)) return false;
        require(pending.enqueue(r.id));
        return true;
    }

    // Preserve queue position
    bool updateRequest(const Request& request) {
        Request r = request;
        r.customerName = trimName(r.customerName);
        r.furnitureName = trimName(r.furnitureName);
        if (!validRequest(r) || !isPending(r.id)) return false;
        r.status = Status::Pending;
        return requests.update(r);
    }

    bool searchRequest(int id, Request& out) const {
        return requests.search(id, out);
    }

    bool cancelRequest(int id) {
        Request r;
        if (!requests.search(id, r) || r.status != Status::Pending)
            return false;
        require(pending.remove(id));
        r.status = Status::Cancelled;
        require(requests.update(r));
        return true;
    }

    // Cancel or complete before deletion
    bool deleteRequest(int id) {
        Request r;
        if (!requests.search(id, r) || r.status == Status::Pending)
            return false;
        completed.remove(id);
        components.removeByRequest(id);
        require(requests.remove(id));
        return true;
    }

    bool addComponent(const Component& component) {
        return isPending(component.requestId) &&
               components.insert(component);
    }

    bool updateComponent(const Component& component) {
        return isPending(component.requestId) &&
               components.update(component);
    }

    bool removeComponent(int requestId, int componentId) {
        return isPending(requestId) && components.remove(requestId, componentId);
    }

    bool searchComponent(int requestId, int componentId, Component& out) const {
        return components.search(requestId, componentId, out);
    }

    // FIFO + component readiness
    bool completeNext(int& out) {
        int id;
        Request r;
        if (!pending.front(id)) return false;
        require(requests.search(id, r) && r.status == Status::Pending);
        if (!components.isReady(id)) return false;

        int removed;
        require(pending.dequeue(removed) && removed == id);
        r.status = Status::Completed;
        require(requests.update(r));
        require(completed.push(id));
        out = id;
        return true;
    }

    bool peekNext(int& out) const { return pending.front(out); }
    bool peekLatestCompletion(int& out) const { return completed.peek(out); }

    // History only; status unchanged
    bool popCompletionHistory(int& out) { return completed.pop(out); }

    void showRequests(std::ostream& out) const { requests.inorder(out); }
    void showPreorder(std::ostream& out) const { requests.preorder(out); }
    void showPending(std::ostream& out) const { pending.display(out); }
    void showHistory(std::ostream& out) const { completed.display(out); }
    void showComponents(int id, std::ostream& out) const {
        components.displayByRequest(id, out);
    }

    // Sort a copy, not the queue
    void showSortedRequests(std::ostream& out) const {
        int n = requests.size();
        if (n == 0) {
            out << "EMPTY\n";
            return;
        }
        std::unique_ptr<Request[]> items(new Request[n]);
        int copied = requests.exportRequests(items.get(), n);
        insertionSortRequests(items.get(), copied);
        for (int i = 0; i < copied; ++i) printRequest(items[i], out);
    }

    void showSummary(std::ostream& out) const {
        out << "Total requests: " << requests.size() << (requests.isEmpty() ? " (EMPTY)" : "") << '\n'
            << "Waiting requests: " << pending.size() << (pending.isEmpty() ? " (EMPTY)" : "") << '\n'
            << "Completion history entries: " << completed.size() << (completed.isEmpty() ? " (EMPTY)" : "") << '\n'
            << "Registered components: " << components.size() << (components.isEmpty() ? " (EMPTY)" : "") << '\n';
    }
};
