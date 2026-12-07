#ifndef SEARCH_RESULT_H
#define SEARCH_RESULT_H

class PageEntry;

// A tuple <page p, relevance r>.
class SearchResult {
private:
    PageEntry* page;
    double relevance;

public:
    SearchResult(PageEntry* p = nullptr, double r = 0.0) : page(p), relevance(r) {}

    PageEntry* getPageEntry() const { return page; }
    double getRelevance() const { return relevance; }

    // Like Java's Comparable: > 0 if this result ranks ABOVE other (more relevant),
    // < 0 if below, 0 if equal. Equal relevance is broken by page name (A before Z).
    int compareTo(const SearchResult& other) const;

    // Two results are the same set element if they refer to the same page.
    bool operator==(const SearchResult& other) const { return page == other.page; }
};

#endif
