#ifndef SEARCH_ENGINE_H
#define SEARCH_ENGINE_H

#include <iostream>
#include <string>
#include <vector>
#include "InvertedPageIndex.h"
#include "MySet.h"
#include "SearchResult.h"

using namespace std;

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
    string webpagesDir;
    ostream& out;

    void addPage(const vector<string>& args);
    void findPagesWhichContainWord(const vector<string>& args);
    void findPositionsOfWordInAPage(const vector<string>& args);
    void findPagesWhichContainAllWords(const vector<string>& args);
    void findPagesWhichContainAnyOfTheseWords(const vector<string>& args);
    void findPagesWhichContainPhrase(const vector<string>& args);

    // Scores every page and returns them sorted by decreasing relevance.
    vector<SearchResult> rank(const MySet<PageEntry*>& pages,
                              const vector<string>& words, bool isPhrase) const;
    static string joinNames(const vector<SearchResult>& results);
    static string joinWords(const vector<string>& words);
    static vector<string> normalizeAll(const vector<string>& words);

public:
    // webpagesDir: folder that holds the webpage files.
    explicit SearchEngine(const string& webpagesDir = "webpages",
                          ostream& out = cout);

    void performAction(const string& actionMessage);
};

#endif
