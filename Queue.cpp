// Owner: Queue
#include "Queue.h"
#include <ostream>
#include <stdexcept>

Queue::Queue() {
    // TODO: Initialize the structure (members already have safe defaults).
}

Queue::~Queue() {
    // TODO: Release all owned nodes.
}

bool Queue::enqueue([[maybe_unused]] int id) {
    // TODO: Queue - implement enqueue according to the handbook.
    throw std::logic_error("TODO: Queue::enqueue");
}

bool Queue::dequeue([[maybe_unused]] int& out) {
    // TODO: Queue - implement dequeue according to the handbook.
    throw std::logic_error("TODO: Queue::dequeue");
}

bool Queue::front([[maybe_unused]] int& out) const {
    // TODO: Queue - implement front according to the handbook.
    throw std::logic_error("TODO: Queue::front");
}

bool Queue::remove([[maybe_unused]] int id) {
    // TODO: Queue - implement remove according to the handbook.
    throw std::logic_error("TODO: Queue::remove");
}

bool Queue::isEmpty() const {
    // TODO: Queue - implement isEmpty according to the handbook.
    throw std::logic_error("TODO: Queue::isEmpty");
}

int Queue::size() const {
    // TODO: Queue - implement size according to the handbook.
    throw std::logic_error("TODO: Queue::size");
}

void Queue::display([[maybe_unused]] std::ostream& out) const {
    // TODO: Queue - implement display according to the handbook.
    throw std::logic_error("TODO: Queue::display");
}

