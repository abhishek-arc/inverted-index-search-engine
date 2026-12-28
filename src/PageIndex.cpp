#include "PageIndex.h"

using namespace std;

void PageIndex::addPositionForWord(const string& str, const Position& p) {
    entries.addPositionForWord(str, p);
}

MyLinkedList<WordEntry*> PageIndex::getWordEntries() const { return entries.getAllWordEntries(); }

WordEntry* PageIndex::getWordEntry(const string& str) const { return entries.getWordEntry(str); }
