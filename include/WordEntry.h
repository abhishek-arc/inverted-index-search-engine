#ifndef WORD_ENTRY_H
#define WORD_ENTRY_H

#include <string>
#include "AVLTree.h"
#include "MyLinkedList.h"
#include "Position.h"

using namespace std;

// For a word str, stores every position where str occurs.
// Positions are kept in an AVL tree ordered by word index.
class WordEntry {
private:
    string word;
    AVLTree positions;

public:
    explicit WordEntry(const string& word);
    WordEntry(const WordEntry&) = delete;
    WordEntry& operator=(const WordEntry&) = delete;

    const string& getWord() const { return word; }

    void addPosition(const Position& position);
    void addPositions(const MyLinkedList<Position>& positions);

    // All positions in increasing word-index order.
    MyLinkedList<Position> getAllPositionsForThisWord() const;

    // O(log n) lookup used by phrase search (see AVLTree::findByTermIndex).
    const Position* findByTermIndex(int termIndex) const;

    int getFrequency() const { return positions.size(); }
};

#endif
