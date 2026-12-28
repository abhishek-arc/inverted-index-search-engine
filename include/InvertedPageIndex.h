#ifndef INVERTED_PAGE_INDEX_H
#define INVERTED_PAGE_INDEX_H

#include <string>
#include <vector>
#include "MyHashTable.h"
#include "MyLinkedList.h"
#include "MySet.h"
#include "PageEntry.h"

using namespace std;

// Inverted index over all added pages: word -> every (page, position) where it occurs.
// Owns the PageEntry objects added to it.
class InvertedPageIndex {
private:
    MyHashTable table;
    MyLinkedList<PageEntry*> pages;

public:
    InvertedPageIndex() = default;
    ~InvertedPageIndex();
    InvertedPageIndex(const InvertedPageIndex&) = delete;
    InvertedPageIndex& operator=(const InvertedPageIndex&) = delete;

    // Adds page p (takes ownership).
    void addPage(PageEntry* p);

    // Returns the page with this name, or nullptr.
    PageEntry* getPage(const string& pageName) const;

    int getPageCount() const { return pages.size(); }
    int getVocabularySize() const { return table.size(); }

    MySet<PageEntry*> getPagesWhichContainWord(const string& str) const;
    MySet<PageEntry*> getPagesWhichContainAllWords(const vector<string>& words) const;
    MySet<PageEntry*> getPagesWhichContainAnyOfTheseWords(const vector<string>& words) const;
    MySet<PageEntry*> getPagesWhichContainPhrase(const vector<string>& str) const;
};

#endif
