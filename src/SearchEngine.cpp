#include "SearchEngine.h"

#include <stdexcept>
#include "MySort.h"
#include "TextUtils.h"

using namespace std;

SearchEngine::SearchEngine(const string& webpagesDir, ostream& out)
    : webpagesDir(webpagesDir), out(out) {}

void SearchEngine::performAction(const string& actionMessage) {
    vector<string> tokens = text::splitWhitespace(actionMessage);
    if (tokens.empty()) return;

    const string action = tokens[0];
    vector<string> args(tokens.begin() + 1, tokens.end());

    if (action == "addPage") addPage(args);
    else if (action == "queryFindPagesWhichContainWord") findPagesWhichContainWord(args);
    else if (action == "queryFindPositionsOfWordInAPage") findPositionsOfWordInAPage(args);
    else if (action == "queryFindPagesWhichContainAllWords") findPagesWhichContainAllWords(args);
    else if (action == "queryFindPagesWhichContainAnyOfTheseWords") findPagesWhichContainAnyOfTheseWords(args);
    else if (action == "queryFindPagesWhichContainPhrase") findPagesWhichContainPhrase(args);
    else out << "Unknown action: " << action << "\n";
}

// ---------------------------------------------------------------- actions

void SearchEngine::addPage(const vector<string>& args) {
    if (args.size() != 1) {
        out << "Usage: addPage <pageName>\n";
        return;
    }
    const string& name = args[0];
    if (index.getPage(name) != nullptr) {
        out << "Webpage " << name << " is already added\n";
        return;
    }
    string path = webpagesDir.empty() ? name : webpagesDir + "/" + name;
    try {
        index.addPage(new PageEntry(name, path, index.getPageCount()));
    } catch (const runtime_error&) {
        out << "Error: webpage " << name << " not found\n";
    }
}

void SearchEngine::findPagesWhichContainWord(const vector<string>& args) {
    if (args.size() != 1) {
        out << "Usage: queryFindPagesWhichContainWord <word>\n";
        return;
    }
    vector<string> words = normalizeAll(args);
    MySet<PageEntry*> pages = index.getPagesWhichContainWord(words[0]);
    if (pages.isEmpty()) {
        out << "No webpage contains word " << args[0] << "\n";
        return;
    }
    out << joinNames(rank(pages, words, false)) << "\n";
}

void SearchEngine::findPositionsOfWordInAPage(const vector<string>& args) {
    if (args.size() != 2) {
        out << "Usage: queryFindPositionsOfWordInAPage <word> <pageName>\n";
        return;
    }
    const string& word = args[0];
    const string& pageName = args[1];
    PageEntry* page = index.getPage(pageName);
    WordEntry* entry = page ? page->getPageIndex().getWordEntry(text::normalizeWord(word)) : nullptr;
    if (entry == nullptr) {
        out << "Webpage " << pageName << " does not contain word " << word << "\n";
        return;
    }
    string line;
    for (const Position& p : entry->getAllPositionsForThisWord()) {
        if (!line.empty()) line += ", ";
        line += to_string(p.getWordIndex());
    }
    out << line << "\n";
}

void SearchEngine::findPagesWhichContainAllWords(const vector<string>& args) {
    if (args.empty()) {
        out << "Usage: queryFindPagesWhichContainAllWords <word1> <word2> ...\n";
        return;
    }
    vector<string> words = normalizeAll(args);
    MySet<PageEntry*> pages = index.getPagesWhichContainAllWords(words);
    if (pages.isEmpty()) {
        out << "No webpage contains all of these words: " << joinWords(args) << "\n";
        return;
    }
    out << joinNames(rank(pages, words, false)) << "\n";
}

void SearchEngine::findPagesWhichContainAnyOfTheseWords(const vector<string>& args) {
    if (args.empty()) {
        out << "Usage: queryFindPagesWhichContainAnyOfTheseWords <word1> <word2> ...\n";
        return;
    }
    vector<string> words = normalizeAll(args);
    MySet<PageEntry*> pages = index.getPagesWhichContainAnyOfTheseWords(words);
    if (pages.isEmpty()) {
        out << "No webpage contains any of these words: " << joinWords(args) << "\n";
        return;
    }
    out << joinNames(rank(pages, words, false)) << "\n";
}

void SearchEngine::findPagesWhichContainPhrase(const vector<string>& args) {
    if (args.empty()) {
        out << "Usage: queryFindPagesWhichContainPhrase <word1> <word2> ...\n";
        return;
    }
    vector<string> words = normalizeAll(args);
    MySet<PageEntry*> pages = index.getPagesWhichContainPhrase(words);
    if (pages.isEmpty()) {
        out << "No webpage contains phrase \"" << joinWords(args) << "\"\n";
        return;
    }
    out << joinNames(rank(pages, words, true)) << "\n";
}

// ---------------------------------------------------------------- helpers

vector<SearchResult> SearchEngine::rank(const MySet<PageEntry*>& pages,
                                        const vector<string>& words, bool isPhrase) const {
    MySet<SearchResult> results;
    for (PageEntry* p : pages) {
        results.addElement(SearchResult(p, p->getRelevanceOfPage(words, isPhrase)));
    }
    MySort sorter;
    return sorter.sortThisList(results);
}

string SearchEngine::joinNames(const vector<SearchResult>& results) {
    string s;
    for (const SearchResult& r : results) {
        if (!s.empty()) s += ", ";
        s += r.getPageEntry()->getName();
    }
    return s;
}

string SearchEngine::joinWords(const vector<string>& words) {
    string s;
    for (const string& w : words) {
        if (!s.empty()) s += " ";
        s += w;
    }
    return s;
}

vector<string> SearchEngine::normalizeAll(const vector<string>& words) {
    vector<string> out;
    for (const string& w : words) out.push_back(text::normalizeWord(w));
    return out;
}
