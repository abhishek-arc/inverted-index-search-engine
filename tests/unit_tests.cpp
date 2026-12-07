#include <cassert>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "AVLTree.h"
#include "InvertedPageIndex.h"
#include "MyHashTable.h"
#include "MyLinkedList.h"
#include "MySet.h"
#include "MySort.h"
#include "PageEntry.h"
#include "Position.h"
#include "SearchEngine.h"
#include "SearchResult.h"
#include "TextUtils.h"
#include "WordEntry.h"

namespace fs = std::filesystem;

namespace {

int testsPassed = 0;

void check(bool condition, const char* expr, int line) {
    if (!condition) {
        std::cerr << "FAIL at line " << line << ": " << expr << "\n";
        std::exit(1);
    }
}

#define CHECK(expr) check((expr), #expr, __LINE__)

struct TempDir {
    fs::path path;
    explicit TempDir(const std::string& name) {
        path = fs::temp_directory_path() / name;
        fs::remove_all(path);
        fs::create_directories(path);
    }
    ~TempDir() {
        std::error_code ec;
        fs::remove_all(path, ec);
    }
    std::string writePage(const std::string& name, const std::string& content) const {
        fs::path file = path / name;
        std::ofstream out(file);
        out << content;
        return file.string();
    }
};

void testMyLinkedList() {
    MyLinkedList<int> list;
    CHECK(list.isEmpty());
    CHECK(list.size() == 0);

    list.addLast(2);
    list.addFirst(1);
    list.addLast(3);
    CHECK(list.size() == 3);
    CHECK(list.getFirst() == 1);
    CHECK(list.getLast() == 3);
    CHECK(list.get(1) == 2);
    CHECK(list.contains(2));
    CHECK(!list.contains(99));

    // Remove middle, head, tail, and non-existent
    CHECK(list.remove(2));
    CHECK(!list.remove(2));
    CHECK(list.size() == 2);
    CHECK(list.remove(1));
    CHECK(list.getFirst() == 3);
    CHECK(list.remove(3));
    CHECK(list.isEmpty());

    // Copy and move semantics
    list.addLast(10);
    list.addLast(20);
    MyLinkedList<int> copied(list);
    CHECK(copied.size() == 2 && copied.get(0) == 10 && copied.get(1) == 20);

    MyLinkedList<int> moved(std::move(copied));
    CHECK(moved.size() == 2 && moved.get(0) == 10 && moved.get(1) == 20);
    CHECK(copied.isEmpty());

    bool threw = false;
    try {
        (void)moved.get(5);
    } catch (const std::out_of_range&) {
        threw = true;
    }
    CHECK(threw);
    ++testsPassed;
}

void testMySet() {
    MySet<int> a;
    a.addElement(1);
    a.addElement(2);
    a.addElement(2);
    a.addElement(3);
    CHECK(a.size() == 3);

    MySet<int> b;
    b.addElement(3);
    b.addElement(4);

    MySet<int> u = a.unionWith(b);
    CHECK(u.size() == 4);
    for (int x : {1, 2, 3, 4}) CHECK(u.contains(x));

    MySet<int> inter = a.intersection(b);
    CHECK(inter.size() == 1);
    CHECK(inter.contains(3));

    MySet<int> empty;
    CHECK(a.intersection(empty).isEmpty());
    CHECK(a.unionWith(empty).size() == 3);
    ++testsPassed;
}

void testAVLTree() {
    AVLTree tree;
    // Sequential ascending insertion (worst case for unbalanced BST)
    for (int i = 1; i <= 255; ++i) {
        CHECK(tree.insert(Position(nullptr, i, i)));
    }
    CHECK(!tree.insert(Position(nullptr, 42, 42)));  // duplicate rejected
    CHECK(tree.size() == 255);
    CHECK(tree.isBalanced());
    CHECK(tree.isValidBST());
    // AVL height bound: < 1.44 * log2(n + 2)
    CHECK(tree.height() <= 11);

    // Random-like insertions in a second tree
    AVLTree randomTree;
    unsigned int seed = 123456789u;
    for (int i = 0; i < 1000; ++i) {
        seed = seed * 1664525u + 1013904223u;
        int idx = static_cast<int>(seed % 2000) + 1;
        randomTree.insert(Position(nullptr, idx, idx));
    }
    CHECK(randomTree.isBalanced());
    CHECK(randomTree.isValidBST());

    MyLinkedList<Position> ordered;
    randomTree.inOrder(ordered);
    CHECK(ordered.size() == randomTree.size());
    int prev = 0;
    for (const Position& p : ordered) {
        CHECK(p.getWordIndex() > prev);
        prev = p.getWordIndex();
    }

    // findByTermIndex
    CHECK(tree.findByTermIndex(1) != nullptr);
    CHECK(tree.findByTermIndex(128)->getWordIndex() == 128);
    CHECK(tree.findByTermIndex(255) != nullptr);
    CHECK(tree.findByTermIndex(999) == nullptr);
    ++testsPassed;
}

void testMyHashTable() {
    MyHashTable table;
    // Insert enough unique words to trigger multiple rehashes (initial capacity = 101)
    for (int i = 0; i < 300; ++i) {
        std::string w = "word_" + std::to_string(i);
        table.addPositionForWord(w, Position(nullptr, i + 1, i + 1));
    }
    CHECK(table.size() == 300);
    for (int i = 0; i < 300; ++i) {
        std::string w = "word_" + std::to_string(i);
        WordEntry* e = table.getWordEntry(w);
        CHECK(e != nullptr);
        CHECK(e->getFrequency() == 1);
    }

    // Merging WordEntry into existing entry
    WordEntry extra("word_0");
    extra.addPosition(Position(nullptr, 500, 500));
    table.addPositionsForWord(extra);
    CHECK(table.getWordEntry("word_0")->getFrequency() == 2);
    ++testsPassed;
}

void testTextUtils() {
    CHECK(text::toLower("C++Stack") == "c++stack");
    CHECK(text::normalizeWord("Stacks") == "stack");
    CHECK(text::normalizeWord("STRUCTURES") == "structure");
    CHECK(text::normalizeWord("applications") == "application");

    for (const char* cw : {"a", "an", "the", "they", "these", "this", "for", "is",
                           "are", "was", "of", "or", "and", "does", "will", "whose"}) {
        CHECK(text::isConnectorWord(cw));
    }
    CHECK(!text::isConnectorWord("in"));
    CHECK(!text::isConnectorWord("stack"));

    std::vector<std::string> tokens = text::tokenize("Data-structures; (C++) [test]!");
    CHECK(tokens.size() == 4);
    CHECK(tokens[0] == "data");
    CHECK(tokens[1] == "structures");
    CHECK(tokens[2] == "c++");
    CHECK(tokens[3] == "test");
    ++testsPassed;
}

void testPageAndPhraseRelevance() {
    TempDir dir("search_engine_unit_tests");
    std::string p1Path = dir.writePage(
        "p1", "Data structures is the study of structures for storing data.");

    PageEntry p1("p1", p1Path, 0);
    // "data"(1), "structures"(2), "is"(3,skip), "the"(4,skip), "study"(5),
    // "of"(6,skip), "structures"(7), "for"(8,skip), "storing"(9), "data"(10)
    CHECK(p1.getTotalWords() == 10);
    CHECK(p1.containsWord("data"));
    CHECK(p1.containsWord("structure"));
    CHECK(!p1.containsWord("is"));

    // Phrase matching across skipped connector words
    CHECK(p1.containsPhrase({"data", "structure"}));
    CHECK(p1.containsPhrase({"data", "structure", "study"}));
    CHECK(p1.containsPhrase({"data", "structure", "study", "structure"}));
    CHECK(!p1.containsPhrase({"study", "data"}));

    // Relevance of "data": 1/1^2 + 1/10^2 = 1.01
    double relData = p1.getRelevanceOfPage({"data"}, false);
    CHECK(std::fabs(relData - 1.01) < 1e-9);

    // Relevance of phrase "data structure study": starts at position 1 -> 1.0
    double relPhrase = p1.getRelevanceOfPage({"data", "structure", "study"}, true);
    CHECK(std::fabs(relPhrase - 1.0) < 1e-9);

    // Missing file throws
    bool threw = false;
    try {
        PageEntry missing("nope", (dir.path / "nope").string(), 1);
    } catch (const std::runtime_error&) {
        threw = true;
    }
    CHECK(threw);
    ++testsPassed;
}

void testSortAndBM25() {
    TempDir dir("search_engine_bm25_tests");
    dir.writePage("alpha", "stack queue tree graph node edge list heap");
    dir.writePage("beta", "stack stack stack queue");
    dir.writePage("gamma", "queue tree graph");

    // Positional ranking
    {
        std::ostringstream out;
        SearchEngine engine(dir.path.string(), out, ScoringMode::Positional);
        engine.performAction("addPage alpha");
        engine.performAction("addPage beta");
        engine.performAction("addPage gamma");
        engine.performAction("queryFindPagesWhichContainWord stack");
        // beta has 1/1 + 1/4 + 1/9 = 1.3611; alpha has 1/1 = 1.0
        CHECK(out.str() == "beta, alpha\n");
    }

    // BM25 ranking
    {
        std::ostringstream out;
        SearchEngine engine(dir.path.string(), out, ScoringMode::BM25);
        engine.performAction("addPage alpha");
        engine.performAction("addPage beta");
        engine.performAction("addPage gamma");
        engine.performAction("queryFindPagesWhichContainWord stack");
        // beta has higher TF (3 vs 1) and shorter doc length (4 vs 8), so beta ranks first
        CHECK(out.str() == "beta, alpha\n");
    }

    // Alphabetical tie-breaking in SearchResult & MySort
    PageEntry a("alpha", (dir.path / "alpha").string(), 0);
    PageEntry b("beta", (dir.path / "beta").string(), 1);
    MySet<SearchResult> results;
    results.addElement(SearchResult(&b, 1.0));
    results.addElement(SearchResult(&a, 1.0));
    MySort sorter;
    std::vector<SearchResult> sorted = sorter.sortThisList(results);
    CHECK(sorted.size() == 2);
    CHECK(sorted[0].getPageEntry()->getName() == "alpha");
    CHECK(sorted[1].getPageEntry()->getName() == "beta");
    ++testsPassed;
}

}  // namespace

int main() {
    testMyLinkedList();
    testMySet();
    testAVLTree();
    testMyHashTable();
    testTextUtils();
    testPageAndPhraseRelevance();
    testSortAndBM25();

    std::cout << "All " << testsPassed << " unit test groups passed.\n";
    return 0;
}
