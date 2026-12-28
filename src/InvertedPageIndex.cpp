#include "InvertedPageIndex.h"

using namespace std;

InvertedPageIndex::~InvertedPageIndex() {
    for (PageEntry* p : pages) delete p;
}

void InvertedPageIndex::addPage(PageEntry* p) {
    pages.addLast(p);
    for (WordEntry* entry : p->getPageIndex().getWordEntries()) {
        table.addPositionsForWord(*entry);
    }
}

PageEntry* InvertedPageIndex::getPage(const string& pageName) const {
    for (PageEntry* p : pages) {
        if (p->getName() == pageName) return p;
    }
    return nullptr;
}

MySet<PageEntry*> InvertedPageIndex::getPagesWhichContainWord(const string& str) const {
    MySet<PageEntry*> result;
    WordEntry* entry = table.getWordEntry(str);
    if (entry == nullptr) return result;
    for (const Position& p : entry->getAllPositionsForThisWord()) {
        result.addElement(p.getPageEntry());
    }
    return result;
}

MySet<PageEntry*> InvertedPageIndex::getPagesWhichContainAllWords(const vector<string>& words) const {
    if (words.empty()) return MySet<PageEntry*>();
    MySet<PageEntry*> result = getPagesWhichContainWord(words[0]);
    for (size_t i = 1; i < words.size() && !result.isEmpty(); ++i) {
        result = result.intersection(getPagesWhichContainWord(words[i]));
    }
    return result;
}

MySet<PageEntry*> InvertedPageIndex::getPagesWhichContainAnyOfTheseWords(const vector<string>& words) const {
    MySet<PageEntry*> result;
    for (const string& w : words) {
        result = result.unionWith(getPagesWhichContainWord(w));
    }
    return result;
}

MySet<PageEntry*> InvertedPageIndex::getPagesWhichContainPhrase(const vector<string>& str) const {
    MySet<PageEntry*> result;
    // only pages containing every word can contain the phrase
    for (PageEntry* p : getPagesWhichContainAllWords(str)) {
        if (p->containsPhrase(str)) result.addElement(p);
    }
    return result;
}
