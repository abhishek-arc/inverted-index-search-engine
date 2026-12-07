#ifndef MY_SORT_H
#define MY_SORT_H

#include <vector>
#include "MySet.h"

// Sorts a set of comparable objects (any type with int compareTo(const T&) const)
// using merge sort. The returned list satisfies: if a < b then
// list[a].compareTo(list[b]) >= 0, i.e. it is in DECREASING order.
class MySort {
public:
    template <class Sortable>
    std::vector<Sortable> sortThisList(const MySet<Sortable>& listOfSortableEntries) const {
        std::vector<Sortable> items;
        for (const Sortable& s : listOfSortableEntries) items.push_back(s);
        if (items.size() > 1) {
            std::vector<Sortable> buffer(items.size());
            mergeSort(items, buffer, 0, items.size());
        }
        return items;
    }

private:
    template <class Sortable>
    static void mergeSort(std::vector<Sortable>& a, std::vector<Sortable>& buf, size_t lo, size_t hi) {
        if (hi - lo < 2) return;
        size_t mid = lo + (hi - lo) / 2;
        mergeSort(a, buf, lo, mid);
        mergeSort(a, buf, mid, hi);

        size_t i = lo, j = mid, k = lo;
        while (i < mid && j < hi) {
            // take from the left half while it ranks at least as high (stable)
            if (a[i].compareTo(a[j]) >= 0) buf[k++] = a[i++];
            else buf[k++] = a[j++];
        }
        while (i < mid) buf[k++] = a[i++];
        while (j < hi) buf[k++] = a[j++];
        for (size_t t = lo; t < hi; ++t) a[t] = buf[t];
    }
};

#endif
