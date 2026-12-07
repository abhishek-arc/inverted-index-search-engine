#include "SearchEngine.h"

#include <stdexcept>
#include "MySort.h"
#include "TextUtils.h"

SearchEngine::SearchEngine(const std::string& webpagesDir, std::ostream& out, ScoringMode mode)
    : webpagesDir(webpagesDir), out(out), scoringMode(mode) {}

void SearchEngine::performAction(const std::string& actionMessage) {
    std::vector<std::string> tokens = text::splitWhitespace(actionMessage);
    if (tokens.empty()) return;

    const std::string action = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());

    if (action == "addPage") addPage(args);
    else if (action == "queryFindPagesWhichContainWord") findPagesWhichContainWord(args);
    else if (action == "queryFindPositionsOfWordInAPage") findPositionsOfWordInAPage(args);
    else if (action == "queryFindPagesWhichContainAllWords") findPagesWhichContainAllWords(args);
    else if (action == "queryFindPagesWhichContainAnyOfTheseWords") findPagesWhichContainAnyOfTheseWords(args);
    else if (action == "queryFindPagesWhichContainPhrase") findPagesWhichContainPhrase(args);
    else out << "Unknown action: " << action << "\n";
}

// ---------------------------------------------------------------- actions

void SearchEngine::addPage(const std::vector<std::string>& args) {
    if (args.size() != 1) {
        out << "Usage: addPage <pageName>\n";
        return;
    }
    const std::string& name = args[0];
    if (index.getPage(name) != nullptr) {
        out << "Webpage " << name << " is already added\n";
        return;
    }
    std::string path = webpagesDir.empty() ? name : webpagesDir + "/" + name;
    try {
        index.addPage(new PageEntry(name, path, index.getPageCount()));
    } catch (const std::runtime_error&) {
        out << "Error: webpage " << name << " not found\n";
    }
}

void SearchEngine::findPagesWhichContainWord(const std::vector<std::string>& args) {
    if (args.size() != 1) {
        out << "Usage: queryFindPagesWhichContainWord <word>\n";
        return;
    }
    std::vector<std::string> words = normalizeAll(args);
    MySet<PageEntry*> pages = index.getPagesWhichContainWord(words[0]);
    if (pages.isEmpty()) {
        out << "No webpage contains word " << args[0] << "\n";
        return;
    }
    out << joinNames(rank(pages, words, false)) << "\n";
}

void SearchEngine::findPositionsOfWordInAPage(const std::vector<std::string>& args) {
    if (args.size() != 2) {
        out << "Usage: queryFindPositionsOfWordInAPage <word> <pageName>\n";
        return;
    }
    const std::string& word = args[0];
    const std::string& pageName = args[1];
    PageEntry* page = index.getPage(pageName);
    WordEntry* entry = page ? page->getPageIndex().getWordEntry(text::normalizeWord(word)) : nullptr;
    if (entry == nullptr) {
        out << "Webpage " << pageName << " does not contain word " << word << "\n";
        return;
    }
    std::string line;
    for (const Position& p : entry->getAllPositionsForThisWord()) {
        if (!line.empty()) line += ", ";
        line += std::to_string(p.getWordIndex());
    }
    out << line << "\n";
}

void SearchEngine::findPagesWhichContainAllWords(const std::vector<std::string>& args) {
    if (args.empty()) {
        out << "Usage: queryFindPagesWhichContainAllWords <word1> <word2> ...\n";
        return;
    }
    std::vector<std::string> words = normalizeAll(args);
    MySet<PageEntry*> pages = index.getPagesWhichContainAllWords(words);
    if (pages.isEmpty()) {
        out << "No webpage contains all of these words: " << joinWords(args) << "\n";
        return;
    }
    out << joinNames(rank(pages, words, false)) << "\n";
}

void SearchEngine::findPagesWhichContainAnyOfTheseWords(const std::vector<std::string>& args) {
    if (args.empty()) {
        out << "Usage: queryFindPagesWhichContainAnyOfTheseWords <word1> <word2> ...\n";
        return;
    }
    std::vector<std::string> words = normalizeAll(args);
    MySet<PageEntry*> pages = index.getPagesWhichContainAnyOfTheseWords(words);
    if (pages.isEmpty()) {
        out << "No webpage contains any of these words: " << joinWords(args) << "\n";
        return;
    }
    out << joinNames(rank(pages, words, false)) << "\n";
}

void SearchEngine::findPagesWhichContainPhrase(const std::vector<std::string>& args) {
    if (args.empty()) {
        out << "Usage: queryFindPagesWhichContainPhrase <word1> <word2> ...\n";
        return;
    }
    std::vector<std::string> words = normalizeAll(args);
    MySet<PageEntry*> pages = index.getPagesWhichContainPhrase(words);
    if (pages.isEmpty()) {
        out << "No webpage contains phrase \"" << joinWords(args) << "\"\n";
        return;
    }
    out << joinNames(rank(pages, words, true)) << "\n";
}

// ---------------------------------------------------------------- helpers

std::vector<SearchResult> SearchEngine::rank(const MySet<PageEntry*>& pages,
                                             const std::vector<std::string>& words, bool isPhrase) const {
    MySet<SearchResult> results;
    for (PageEntry* p : pages) {
        double score = (scoringMode == ScoringMode::BM25)
                           ? index.getBM25Score(p, words, isPhrase)
                           : p->getRelevanceOfPage(words, isPhrase);
        results.addElement(SearchResult(p, score));
    }
    MySort sorter;
    return sorter.sortThisList(results);
}

std::string SearchEngine::joinNames(const std::vector<SearchResult>& results) {
    std::string s;
    for (const SearchResult& r : results) {
        if (!s.empty()) s += ", ";
        s += r.getPageEntry()->getName();
    }
    return s;
}

std::string SearchEngine::joinWords(const std::vector<std::string>& words) {
    std::string s;
    for (const std::string& w : words) {
        if (!s.empty()) s += " ";
        s += w;
    }
    return s;
}

std::vector<std::string> SearchEngine::normalizeAll(const std::vector<std::string>& words) {
    std::vector<std::string> out;
    for (const std::string& w : words) out.push_back(text::normalizeWord(w));
    return out;
}
