#include "SearchResult.h"

#include <cmath>
#include "PageEntry.h"

using namespace std;

int SearchResult::compareTo(const SearchResult& other) const {
    const double EPS = 1e-12;
    double diff = relevance - other.relevance;
    if (fabs(diff) > EPS) return diff > 0 ? 1 : -1;
    if (page == nullptr || other.page == nullptr) return 0;
    // alphabetically earlier name ranks higher
    int c = page->getName().compare(other.page->getName());
    if (c < 0) return 1;
    if (c > 0) return -1;
    return 0;
}
