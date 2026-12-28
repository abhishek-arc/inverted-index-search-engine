#ifndef MY_LINKED_LIST_H
#define MY_LINKED_LIST_H

#include <cstddef>
#include <stdexcept>

using namespace std;

// A generic singly linked list with O(1) insertion at both ends.
template <class T>
class MyLinkedList {
private:
    struct Node {
        T data;
        Node* next;
        explicit Node(const T& d) : data(d), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int count;

    void copyFrom(const MyLinkedList& other) {
        for (Node* cur = other.head; cur != nullptr; cur = cur->next) {
            addLast(cur->data);
        }
    }

public:
    // ---- forward iterator so the list works with range-based for loops ----
    class Iterator {
    private:
        Node* node;
    public:
        explicit Iterator(Node* n) : node(n) {}
        T& operator*() const { return node->data; }
        T* operator->() const { return &node->data; }
        Iterator& operator++() { node = node->next; return *this; }
        bool operator!=(const Iterator& o) const { return node != o.node; }
        bool operator==(const Iterator& o) const { return node == o.node; }
    };

    class ConstIterator {
    private:
        const Node* node;
    public:
        explicit ConstIterator(const Node* n) : node(n) {}
        const T& operator*() const { return node->data; }
        const T* operator->() const { return &node->data; }
        ConstIterator& operator++() { node = node->next; return *this; }
        bool operator!=(const ConstIterator& o) const { return node != o.node; }
        bool operator==(const ConstIterator& o) const { return node == o.node; }
    };

    MyLinkedList() : head(nullptr), tail(nullptr), count(0) {}

    MyLinkedList(const MyLinkedList& other) : head(nullptr), tail(nullptr), count(0) {
        copyFrom(other);
    }

    MyLinkedList(MyLinkedList&& other) noexcept
        : head(other.head), tail(other.tail), count(other.count) {
        other.head = nullptr;
        other.tail = nullptr;
        other.count = 0;
    }

    MyLinkedList& operator=(const MyLinkedList& other) {
        if (this != &other) {
            clear();
            copyFrom(other);
        }
        return *this;
    }

    MyLinkedList& operator=(MyLinkedList&& other) noexcept {
        if (this != &other) {
            clear();
            head = other.head;
            tail = other.tail;
            count = other.count;
            other.head = nullptr;
            other.tail = nullptr;
            other.count = 0;
        }
        return *this;
    }

    ~MyLinkedList() { clear(); }

    void addFirst(const T& value) {
        Node* n = new Node(value);
        n->next = head;
        head = n;
        if (tail == nullptr) tail = n;
        ++count;
    }

    void addLast(const T& value) {
        Node* n = new Node(value);
        if (tail == nullptr) {
            head = tail = n;
        } else {
            tail->next = n;
            tail = n;
        }
        ++count;
    }

    // Removes the first element equal to value. Returns true if something was removed.
    bool remove(const T& value) {
        Node* prev = nullptr;
        for (Node* cur = head; cur != nullptr; prev = cur, cur = cur->next) {
            if (cur->data == value) {
                if (prev == nullptr) head = cur->next;
                else prev->next = cur->next;
                if (cur == tail) tail = prev;
                delete cur;
                --count;
                return true;
            }
        }
        return false;
    }

    bool contains(const T& value) const {
        for (Node* cur = head; cur != nullptr; cur = cur->next) {
            if (cur->data == value) return true;
        }
        return false;
    }

    T& getFirst() {
        if (head == nullptr) throw out_of_range("MyLinkedList::getFirst on empty list");
        return head->data;
    }

    T& getLast() {
        if (tail == nullptr) throw out_of_range("MyLinkedList::getLast on empty list");
        return tail->data;
    }

    T& get(int index) {
        if (index < 0 || index >= count) throw out_of_range("MyLinkedList::get index out of range");
        Node* cur = head;
        for (int i = 0; i < index; ++i) cur = cur->next;
        return cur->data;
    }

    void clear() {
        while (head != nullptr) {
            Node* next = head->next;
            delete head;
            head = next;
        }
        tail = nullptr;
        count = 0;
    }

    int size() const { return count; }
    bool isEmpty() const { return count == 0; }

    Iterator begin() { return Iterator(head); }
    Iterator end() { return Iterator(nullptr); }
    ConstIterator begin() const { return ConstIterator(head); }
    ConstIterator end() const { return ConstIterator(nullptr); }
};

#endif
