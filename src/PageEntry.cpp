#include "PageEntry.h"

#include <fstream>
#include <stdexcept>
#include "TextUtils.h"

PageEntry::PageEntry(const std::string& pageName, const std::string& filePath, int id)
    : pageName(pageName), id(id), totalWords(0) {
    std::ifstream in(filePath);
    if (!in) throw std::runtime_error("cannot open " + filePath);

    int wordIndex = 0;   // counts every word, connectors included
    int termIndex = 0;   // counts only stored (non-connector) words
    std::string line;
    while (std::getline(in, line)) {
        for (const std::string& token : text::tokenize(line)) {
            ++wordIndex;
            if (text::isConnectorWord(token)) continue;
            ++termIndex;
            pageIndex.addPositionForWord(text::normalizeWord(token), Position(this, wordIndex, termIndex));
        }
    }
    totalWords = wordIndex;
}

int PageEntry::getTermFrequency(const std::string& word) const {
    WordEntry* entry = pageIndex.getWordEntry(word);
    return entry ? entry->getFrequency() : 0;
}

double PageEntry::getRelevanceOfWord(const std::string& word) const {
    WordEntry* entry = pageIndex.getWordEntry(word);
    if (entry == nullptr) return 0.0;
    double score = 0.0;
    for (const Position& p : entry->getAllPositionsForThisWord()) {
        double k = p.getWordIndex();
        score += 1.0 / (k * k);
    }
    return score;
}

MyLinkedList<int> PageEntry::getPhraseStartPositions(const std::vector<std::string>& words) const {
    MyLinkedList<int> starts;
    if (words.empty()) return starts;

    std::vector<WordEntry*> entries;
    for (const std::string& w : words) {
        WordEntry* e = pageIndex.getWordEntry(w);
        if (e == nullptr) return starts;          // some word is missing -> no phrase
        entries.push_back(e);
    }

    for (const Position& first : entries[0]->getAllPositionsForThisWord()) {
        bool match = true;
        for (size_t i = 1; i < entries.size() && match; ++i) {
            // the i-th phrase word must be the i-th next stored word on the page
            match = entries[i]->findByTermIndex(first.getTermIndex() + static_cast<int>(i)) != nullptr;
        }
        if (match) starts.addLast(first.getWordIndex());
    }
    return starts;
}

double PageEntry::getRelevanceOfPage(const std::vector<std::string>& str, bool doTheseWordsRepresentAPhrase) const {
    double score = 0.0;
    if (doTheseWordsRepresentAPhrase) {
        for (int l : getPhraseStartPositions(str)) {
            double d = l;
            score += 1.0 / (d * d);
        }
    } else {
        for (const std::string& w : str) score += getRelevanceOfWord(w);
    }
    return score;
}

bool PageEntry::containsWord(const std::string& word) const {
    return pageIndex.getWordEntry(word) != nullptr;
}

bool PageEntry::containsPhrase(const std::vector<std::string>& words) const {
    return !getPhraseStartPositions(words).isEmpty();
}
