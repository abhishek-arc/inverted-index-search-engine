#include "PageEntry.h"

#include <fstream>
#include <stdexcept>
#include "TextUtils.h"

using namespace std;

PageEntry::PageEntry(const string& pageName, const string& filePath, int id)
    : pageName(pageName), id(id) {
    ifstream in(filePath);
    if (!in) throw runtime_error("cannot open " + filePath);

    int wordIndex = 0;   // counts every word, connectors included
    int termIndex = 0;   // counts only stored (non-connector) words
    string line;
    while (getline(in, line)) {
        for (const string& token : text::tokenize(line)) {
            ++wordIndex;
            if (text::isConnectorWord(token)) continue;
            ++termIndex;
            pageIndex.addPositionForWord(text::normalizeWord(token), Position(this, wordIndex, termIndex));
        }
    }
}

double PageEntry::getRelevanceOfWord(const string& word) const {
    WordEntry* entry = pageIndex.getWordEntry(word);
    if (entry == nullptr) return 0.0;
    double score = 0.0;
    for (const Position& p : entry->getAllPositionsForThisWord()) {
        double k = p.getWordIndex();
        score += 1.0 / (k * k);
    }
    return score;
}

MyLinkedList<int> PageEntry::getPhraseStartPositions(const vector<string>& words) const {
    MyLinkedList<int> starts;
    if (words.empty()) return starts;

    vector<WordEntry*> entries;
    for (const string& w : words) {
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

double PageEntry::getRelevanceOfPage(const vector<string>& str, bool doTheseWordsRepresentAPhrase) const {
    double score = 0.0;
    if (doTheseWordsRepresentAPhrase) {
        for (int l : getPhraseStartPositions(str)) {
            double d = l;
            score += 1.0 / (d * d);
        }
    } else {
        for (const string& w : str) score += getRelevanceOfWord(w);
    }
    return score;
}

bool PageEntry::containsWord(const string& word) const {
    return pageIndex.getWordEntry(word) != nullptr;
}

bool PageEntry::containsPhrase(const vector<string>& words) const {
    return !getPhraseStartPositions(words).isEmpty();
}
