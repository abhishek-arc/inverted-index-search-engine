#ifndef MY_SET_H
#define MY_SET_H

#include "MyLinkedList.h"

// A generic set backed by MyLinkedList. Elements are compared with operator==.
// Note: "union" is a reserved word in C++, so the union operation is named unionWith().
template <class X>
class MySet {
private:
    MyLinkedList<X> items;

public:
    MySet() = default;

    // Adds element only if it is not already present.
    void addElement(const X& element) {
        if (!items.contains(element)) items.addLast(element);
    }

    bool contains(const X& element) const { return items.contains(element); }

    bool removeElement(const X& element) { return items.remove(element); }

    // Returns a new set containing every element in this set or otherSet.
    MySet<X> unionWith(const MySet<X>& otherSet) const {
        MySet<X> result;
        for (const X& x : items) result.addElement(x);
        for (const X& x : otherSet.items) result.addElement(x);
        return result;
    }

    // Returns a new set containing the elements present in both sets.
    MySet<X> intersection(const MySet<X>& otherSet) const {
        MySet<X> result;
        for (const X& x : items) {
            if (otherSet.contains(x)) result.addElement(x);
        }
        return result;
    }

    int size() const { return items.size(); }
    bool isEmpty() const { return items.isEmpty(); }

    typename MyLinkedList<X>::ConstIterator begin() const { return items.begin(); }
    typename MyLinkedList<X>::ConstIterator end() const { return items.end(); }
};

#endif
