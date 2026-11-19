// Owner: Linked List
#include "LinkedList.h"
#include <ostream>
#include <stdexcept>

LinkedList::LinkedList() {
    // TODO: Initialize the structure (members already have safe defaults).
}

LinkedList::~LinkedList() {
    // TODO: Release all owned nodes.
}

bool LinkedList::insert([[maybe_unused]] const Component& component) {
    // TODO: Linked List - implement insert according to the handbook.
    throw std::logic_error("TODO: LinkedList::insert");
}

bool LinkedList::remove([[maybe_unused]] int requestId, [[maybe_unused]] int componentId) {
    // TODO: Linked List - implement remove according to the handbook.
    throw std::logic_error("TODO: LinkedList::remove");
}

bool LinkedList::search([[maybe_unused]] int requestId, [[maybe_unused]] int componentId, [[maybe_unused]] Component& out) const {
    // TODO: Linked List - implement search according to the handbook.
    throw std::logic_error("TODO: LinkedList::search");
}

bool LinkedList::update([[maybe_unused]] const Component& component) {
    // TODO: Linked List - implement update according to the handbook.
    throw std::logic_error("TODO: LinkedList::update");
}

int LinkedList::removeByRequest([[maybe_unused]] int requestId) {
    // TODO: Linked List - implement removeByRequest according to the handbook.
    throw std::logic_error("TODO: LinkedList::removeByRequest");
}

bool LinkedList::isReady([[maybe_unused]] int requestId) const {
    // TODO: Linked List - implement isReady according to the handbook.
    throw std::logic_error("TODO: LinkedList::isReady");
}

bool LinkedList::isEmpty() const {
    // TODO: Linked List - implement isEmpty according to the handbook.
    throw std::logic_error("TODO: LinkedList::isEmpty");
}

int LinkedList::size() const {
    // TODO: Linked List - implement size according to the handbook.
    throw std::logic_error("TODO: LinkedList::size");
}

void LinkedList::displayByRequest([[maybe_unused]] int requestId, [[maybe_unused]] std::ostream& out) const {
    // TODO: Linked List - implement displayByRequest according to the handbook.
    throw std::logic_error("TODO: LinkedList::displayByRequest");
}

