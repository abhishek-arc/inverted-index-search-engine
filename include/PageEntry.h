#ifndef PAGE_ENTRY_H
#define PAGE_ENTRY_H

#include <string>
#include <vector>
#include "MyLinkedList.h"
#include "PageIndex.h"

// All information about one webpage: its name and its page index.
class PageEntry {
private:
    std::string pageName;
    int id;                 // order in which the page was added (used for tie-breaking)
    int totalWords;         // total tokens on the page (counting connector words)
    PageIndex pageIndex;

public:
    // Reads the file at filePath and builds the page index.
    // Throws std::runtime_error if the file cannot be opened.
    PageEntry(const std::string& pageName, const std::string& filePath, int id);
    PageEntry(const PageEntry&) = delete;
    PageEntry& operator=(const PageEntry&) = delete;

    const std::string& getName() const { return pageName; }
    int getId() const { return id; }
    int getTotalWords() const { return totalWords; }
    int getTermFrequency(const std::string& word) const;
    PageIndex& getPageIndex() { return pageIndex; }
    const PageIndex& getPageIndex() const { return pageIndex; }

    // relevance_w(p) = sum over occurrences k of w of 1/k^2
    double getRelevanceOfWord(const std::string& word) const;

    // If doTheseWordsRepresentAPhrase is false: sum of the single-word relevances (AND/OR).
    // If true: sum over every start position l of the phrase of 1/l^2.
    double getRelevanceOfPage(const std::vector<std::string>& str, bool doTheseWordsRepresentAPhrase) const;

    // Word indices (counting connectors) where the phrase starts on this page.
    // Uses each word's AVL tree to look up the next word in O(log n).
    MyLinkedList<int> getPhraseStartPositions(const std::vector<std::string>& words) const;

    bool containsWord(const std::string& word) const;
    bool containsPhrase(const std::vector<std::string>& words) const;
};

#endif
