#ifndef MY_HASH_TABLE_H
#define MY_HASH_TABLE_H

#include <string>
#include <vector>
#include "MyLinkedList.h"
#include "WordEntry.h"

// Hash table (separate chaining) mapping a word to its WordEntry.
// The table owns the WordEntry objects it stores.
class MyHashTable {
private:
    std::vector<MyLinkedList<WordEntry*>> buckets;
    int count;

    static const int INITIAL_CAPACITY = 101;

    // Polynomial rolling hash (base 31) reduced modulo the number of buckets.
    int getHashIndex(const std::string& str) const;
    void rehash();
    WordEntry* getOrCreate(const std::string& word);

public:
    MyHashTable();
    ~MyHashTable();
    MyHashTable(const MyHashTable&) = delete;
    MyHashTable& operator=(const MyHashTable&) = delete;

    // Adds w's word -> positions. Creates a new entry if none exists,
    // otherwise merges w's positions into the existing entry.
    void addPositionsForWord(const WordEntry& w);

    // Convenience: add a single position for a word.
    void addPositionForWord(const std::string& word, const Position& p);

    // Returns the entry for word, or nullptr if absent.
    WordEntry* getWordEntry(const std::string& word) const;

    MyLinkedList<WordEntry*> getAllWordEntries() const;

    int size() const { return count; }
};

#endif
