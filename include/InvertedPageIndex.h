#ifndef INVERTED_PAGE_INDEX_H
#define INVERTED_PAGE_INDEX_H

#include <string>
#include <vector>
#include "MyHashTable.h"
#include "MyLinkedList.h"
#include "MySet.h"
#include "PageEntry.h"

// Inverted index over all added pages: word -> every (page, position) where it occurs.
// Owns the PageEntry objects added to it.
class InvertedPageIndex {
private:
    MyHashTable table;
    MyLinkedList<PageEntry*> pages;
    long long totalCorpusWords = 0;

public:
    InvertedPageIndex() = default;
    ~InvertedPageIndex();
    InvertedPageIndex(const InvertedPageIndex&) = delete;
    InvertedPageIndex& operator=(const InvertedPageIndex&) = delete;

    // Adds page p (takes ownership).
    void addPage(PageEntry* p);

    // Returns the page with this name, or nullptr.
    PageEntry* getPage(const std::string& pageName) const;

    int getPageCount() const { return pages.size(); }
    int getVocabularySize() const { return table.size(); }
    double getAverageDocumentLength() const;
    int getDocumentFrequency(const std::string& word) const;
    double getBM25Score(const PageEntry* page, const std::vector<std::string>& words,
                        bool isPhrase, double k1 = 1.5, double b = 0.75) const;

    MySet<PageEntry*> getPagesWhichContainWord(const std::string& str) const;
    MySet<PageEntry*> getPagesWhichContainAllWords(const std::vector<std::string>& words) const;
    MySet<PageEntry*> getPagesWhichContainAnyOfTheseWords(const std::vector<std::string>& words) const;
    MySet<PageEntry*> getPagesWhichContainPhrase(const std::vector<std::string>& str) const;
};

#endif
