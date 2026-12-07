#ifndef POSITION_H
#define POSITION_H

class PageEntry;

// A tuple <page p, word position i>.
//
// wordIndex  : 1-based position of the word in the page, counting connector words
//              (this is what queries print and what relevance uses).
// termIndex  : 1-based position counting ONLY non-connector words. Two words are
//              adjacent in a phrase when their termIndex values differ by exactly 1,
//              e.g. "data structures is the study" -> data(1) structure(2) study(3).
class Position {
private:
    PageEntry* page;
    int wordIndex;
    int termIndex;

public:
    Position(PageEntry* p = nullptr, int wordIndex = 0, int termIndex = 0)
        : page(p), wordIndex(wordIndex), termIndex(termIndex) {}

    PageEntry* getPageEntry() const { return page; }
    int getWordIndex() const { return wordIndex; }
    int getTermIndex() const { return termIndex; }

    bool operator==(const Position& o) const {
        return page == o.page && wordIndex == o.wordIndex;
    }
};

#endif
