#include "PageIndex.h"

void PageIndex::addPositionForWord(const std::string& str, const Position& p) {
    entries.addPositionForWord(str, p);
}

MyLinkedList<WordEntry*> PageIndex::getWordEntries() const { return entries.getAllWordEntries(); }

WordEntry* PageIndex::getWordEntry(const std::string& str) const { return entries.getWordEntry(str); }
