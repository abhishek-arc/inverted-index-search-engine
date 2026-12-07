#ifndef SEARCH_ENGINE_H
#define SEARCH_ENGINE_H

#include <iostream>
#include <string>
#include <vector>
#include "InvertedPageIndex.h"
#include "MySet.h"
#include "SearchResult.h"

enum class ScoringMode {
    Positional,  // relevance = sum(1 / k^2)
    BM25         // Okapi BM25 ranking using corpus IDF and document length normalization
};

// Interface to the search engine. Supported actions:
//   addPage x
//   queryFindPagesWhichContainWord x
//   queryFindPositionsOfWordInAPage x y
//   queryFindPagesWhichContainAllWords x1 x2 .. xn
//   queryFindPagesWhichContainAnyOfTheseWords x1 x2 .. xn
//   queryFindPagesWhichContainPhrase x1 x2 .. xn
class SearchEngine {
private:
    InvertedPageIndex index;
    std::string webpagesDir;
    std::ostream& out;
    ScoringMode scoringMode;

    void addPage(const std::vector<std::string>& args);
    void findPagesWhichContainWord(const std::vector<std::string>& args);
    void findPositionsOfWordInAPage(const std::vector<std::string>& args);
    void findPagesWhichContainAllWords(const std::vector<std::string>& args);
    void findPagesWhichContainAnyOfTheseWords(const std::vector<std::string>& args);
    void findPagesWhichContainPhrase(const std::vector<std::string>& args);

    // Scores every page and returns them sorted by decreasing relevance.
    std::vector<SearchResult> rank(const MySet<PageEntry*>& pages,
                                   const std::vector<std::string>& words, bool isPhrase) const;
    static std::string joinNames(const std::vector<SearchResult>& results);
    static std::string joinWords(const std::vector<std::string>& words);
    static std::vector<std::string> normalizeAll(const std::vector<std::string>& words);

public:
    // webpagesDir: folder that holds the webpage files.
    explicit SearchEngine(const std::string& webpagesDir = "webpages",
                          std::ostream& out = std::cout,
                          ScoringMode mode = ScoringMode::Positional);

    void setScoringMode(ScoringMode mode) { scoringMode = mode; }
    ScoringMode getScoringMode() const { return scoringMode; }

    void performAction(const std::string& actionMessage);
};

#endif
