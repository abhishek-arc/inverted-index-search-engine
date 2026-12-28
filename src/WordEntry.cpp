#include "WordEntry.h"

using namespace std;

WordEntry::WordEntry(const string& word) : word(word) {}

void WordEntry::addPosition(const Position& position) { positions.insert(position); }

void WordEntry::addPositions(const MyLinkedList<Position>& list) {
    for (const Position& p : list) positions.insert(p);
}

MyLinkedList<Position> WordEntry::getAllPositionsForThisWord() const {
    MyLinkedList<Position> out;
    positions.inOrder(out);
    return out;
}

const Position* WordEntry::findByTermIndex(int termIndex) const {
    return positions.findByTermIndex(termIndex);
}
