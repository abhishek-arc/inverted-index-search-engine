#ifndef PAGE_INDEX_H
#define PAGE_INDEX_H

#include <string>
#include "MyHashTable.h"
#include "MyLinkedList.h"
#include "WordEntry.h"

using namespace std;

// Index of a single webpage: one WordEntry per unique (non-connector) word.
class PageIndex {
private:
    MyHashTable entries;   // word -> WordEntry, for O(1) lookup

public:
    PageIndex() = default;
    PageIndex(const PageIndex&) = delete;
    PageIndex& operator=(const PageIndex&) = delete;

    // Adds p to str's word entry, creating the entry if needed.
    void addPositionForWord(const string& str, const Position& p);

    MyLinkedList<WordEntry*> getWordEntries() const;

    // Returns the entry for str, or nullptr if the word is not on this page.
    WordEntry* getWordEntry(const string& str) const;
};

#endif
