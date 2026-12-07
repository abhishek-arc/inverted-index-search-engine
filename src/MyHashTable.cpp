#include "MyHashTable.h"

MyHashTable::MyHashTable() : buckets(INITIAL_CAPACITY), count(0) {}

MyHashTable::~MyHashTable() {
    for (MyLinkedList<WordEntry*>& chain : buckets) {
        for (WordEntry* e : chain) delete e;
    }
}

int MyHashTable::getHashIndex(const std::string& str) const {
    unsigned long long h = 0;
    for (unsigned char c : str) h = h * 31 + c;
    return static_cast<int>(h % buckets.size());
}

void MyHashTable::rehash() {
    std::vector<MyLinkedList<WordEntry*>> old;
    old.swap(buckets);
    buckets.assign(old.size() * 2 + 1, MyLinkedList<WordEntry*>());
    for (MyLinkedList<WordEntry*>& chain : old) {
        for (WordEntry* e : chain) buckets[getHashIndex(e->getWord())].addLast(e);
    }
}

WordEntry* MyHashTable::getWordEntry(const std::string& word) const {
    const MyLinkedList<WordEntry*>& chain = buckets[getHashIndex(word)];
    for (WordEntry* e : chain) {
        if (e->getWord() == word) return e;
    }
    return nullptr;
}

WordEntry* MyHashTable::getOrCreate(const std::string& word) {
    WordEntry* e = getWordEntry(word);
    if (e != nullptr) return e;
    // keep the load factor below 0.75
    if ((count + 1) * 4 > static_cast<int>(buckets.size()) * 3) rehash();
    e = new WordEntry(word);
    buckets[getHashIndex(word)].addLast(e);
    ++count;
    return e;
}

void MyHashTable::addPositionsForWord(const WordEntry& w) {
    getOrCreate(w.getWord())->addPositions(w.getAllPositionsForThisWord());
}

void MyHashTable::addPositionForWord(const std::string& word, const Position& p) {
    getOrCreate(word)->addPosition(p);
}

MyLinkedList<WordEntry*> MyHashTable::getAllWordEntries() const {
    MyLinkedList<WordEntry*> out;
    for (const MyLinkedList<WordEntry*>& chain : buckets) {
        for (WordEntry* e : chain) out.addLast(e);
    }
    return out;
}
