#ifndef PAGE_ENTRY_H
#define PAGE_ENTRY_H

#include <string>
#include <vector>
#include "MyLinkedList.h"
#include "PageIndex.h"

using namespace std;

// All information about one webpage: its name and its page index.
class PageEntry {
private:
    string pageName;
    int id;                 // order in which the page was added (used for tie-breaking)
    PageIndex pageIndex;

public:
    // Reads the file at filePath and builds the page index.
    // Throws runtime_error if the file cannot be opened.
    PageEntry(const string& pageName, const string& filePath, int id);
    PageEntry(const PageEntry&) = delete;
    PageEntry& operator=(const PageEntry&) = delete;

    const string& getName() const { return pageName; }
    int getId() const { return id; }
    PageIndex& getPageIndex() { return pageIndex; }
    const PageIndex& getPageIndex() const { return pageIndex; }

    // relevance_w(p) = sum over occurrences k of w of 1/k^2
    double getRelevanceOfWord(const string& word) const;

    // If doTheseWordsRepresentAPhrase is false: sum of the single-word relevances (AND/OR).
    // If true: sum over every start position l of the phrase of 1/l^2.
    double getRelevanceOfPage(const vector<string>& str, bool doTheseWordsRepresentAPhrase) const;

    // Word indices (counting connectors) where the phrase starts on this page.
    // Uses each word's AVL tree to look up the next word in O(log n).
    MyLinkedList<int> getPhraseStartPositions(const vector<string>& words) const;

    bool containsWord(const string& word) const;
    bool containsPhrase(const vector<string>& words) const;
};

#endif
