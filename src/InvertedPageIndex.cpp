#include "InvertedPageIndex.h"

#include <cmath>

InvertedPageIndex::~InvertedPageIndex() {
    for (PageEntry* p : pages) delete p;
}

void InvertedPageIndex::addPage(PageEntry* p) {
    pages.addLast(p);
    totalCorpusWords += p->getTotalWords();
    for (WordEntry* entry : p->getPageIndex().getWordEntries()) {
        table.addPositionsForWord(*entry);
    }
}

double InvertedPageIndex::getAverageDocumentLength() const {
    if (pages.isEmpty()) return 0.0;
    return static_cast<double>(totalCorpusWords) / static_cast<double>(pages.size());
}

int InvertedPageIndex::getDocumentFrequency(const std::string& word) const {
    return getPagesWhichContainWord(word).size();
}

double InvertedPageIndex::getBM25Score(const PageEntry* page, const std::vector<std::string>& words,
                                       bool isPhrase, double k1, double b) const {
    if (page == nullptr || pages.isEmpty()) return 0.0;
    double avgdl = getAverageDocumentLength();
    if (avgdl <= 0.0) return 0.0;

    double dl = static_cast<double>(page->getTotalWords());
    double norm = 1.0 - b + b * (dl / avgdl);
    double N = static_cast<double>(pages.size());

    if (isPhrase) {
        double tf = static_cast<double>(page->getPhraseStartPositions(words).size());
        if (tf <= 0.0) return 0.0;
        double df = static_cast<double>(getPagesWhichContainPhrase(words).size());
        double idf = std::log((N - df + 0.5) / (df + 0.5) + 1.0);
        return idf * ((tf * (k1 + 1.0)) / (tf + k1 * norm));
    }

    double score = 0.0;
    for (const std::string& w : words) {
        double tf = static_cast<double>(page->getTermFrequency(w));
        if (tf <= 0.0) continue;
        double df = static_cast<double>(getDocumentFrequency(w));
        double idf = std::log((N - df + 0.5) / (df + 0.5) + 1.0);
        score += idf * ((tf * (k1 + 1.0)) / (tf + k1 * norm));
    }
    return score;
}

PageEntry* InvertedPageIndex::getPage(const std::string& pageName) const {
    for (PageEntry* p : pages) {
        if (p->getName() == pageName) return p;
    }
    return nullptr;
}

MySet<PageEntry*> InvertedPageIndex::getPagesWhichContainWord(const std::string& str) const {
    MySet<PageEntry*> result;
    WordEntry* entry = table.getWordEntry(str);
    if (entry == nullptr) return result;
    for (const Position& p : entry->getAllPositionsForThisWord()) {
        result.addElement(p.getPageEntry());
    }
    return result;
}

MySet<PageEntry*> InvertedPageIndex::getPagesWhichContainAllWords(const std::vector<std::string>& words) const {
    if (words.empty()) return MySet<PageEntry*>();
    MySet<PageEntry*> result = getPagesWhichContainWord(words[0]);
    for (size_t i = 1; i < words.size() && !result.isEmpty(); ++i) {
        result = result.intersection(getPagesWhichContainWord(words[i]));
    }
    return result;
}

MySet<PageEntry*> InvertedPageIndex::getPagesWhichContainAnyOfTheseWords(const std::vector<std::string>& words) const {
    MySet<PageEntry*> result;
    for (const std::string& w : words) {
        result = result.unionWith(getPagesWhichContainWord(w));
    }
    return result;
}

MySet<PageEntry*> InvertedPageIndex::getPagesWhichContainPhrase(const std::vector<std::string>& str) const {
    MySet<PageEntry*> result;
    // only pages containing every word can contain the phrase
    for (PageEntry* p : getPagesWhichContainAllWords(str)) {
        if (p->containsPhrase(str)) result.addElement(p);
    }
    return result;
}
