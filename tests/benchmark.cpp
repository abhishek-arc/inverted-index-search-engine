#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "InvertedPageIndex.h"
#include "MySort.h"
#include "PageEntry.h"
#include "SearchResult.h"

namespace fs = std::filesystem;

namespace {

struct TempCorpus {
    fs::path dir;
    explicit TempCorpus(const std::string& name) {
        dir = fs::temp_directory_path() / name;
        fs::remove_all(dir);
        fs::create_directories(dir);
    }
    ~TempCorpus() {
        std::error_code ec;
        fs::remove_all(dir, ec);
    }
};

template <typename Fn>
double measureMicros(int iterations, Fn&& fn, std::vector<double>& samplesUs) {
    samplesUs.clear();
    samplesUs.reserve(iterations);
    for (int i = 0; i < iterations; ++i) {
        auto t0 = std::chrono::steady_clock::now();
        fn(i);
        auto t1 = std::chrono::steady_clock::now();
        double us = std::chrono::duration<double, std::micro>(t1 - t0).count();
        samplesUs.push_back(us);
    }
    double sum = 0.0;
    for (double s : samplesUs) sum += s;
    return sum / static_cast<double>(samplesUs.size());
}

double percentile(std::vector<double>& samples, double p) {
    std::sort(samples.begin(), samples.end());
    size_t idx = static_cast<size_t>(p * static_cast<double>(samples.size() - 1));
    return samples[idx];
}

}  // namespace

int main(int argc, char* argv[]) {
    const int numDocs = argc > 1 ? std::stoi(argv[1]) : 1000;
    const int wordsPerDoc = argc > 2 ? std::stoi(argv[2]) : 250;
    const int numQueries = argc > 3 ? std::stoi(argv[3]) : 500;

    static const char* const VOCAB[] = {
        "data", "structure", "stack", "queue", "tree", "avl", "hash", "table",
        "graph", "search", "engine", "index", "inverted", "algorithm", "memory",
        "pointer", "node", "leaf", "balance", "rotation", "query", "phrase",
        "relevance", "score", "document", "webpage", "token", "parser", "vector",
        "sort", "merge", "binary", "heap", "cache", "latency", "throughput",
        "the", "is", "of", "and", "for", "in"
    };
    const int vocabCount = static_cast<int>(sizeof(VOCAB) / sizeof(VOCAB[0]));

    TempCorpus corpus("search_engine_bench");
    std::vector<std::string> names;
    names.reserve(numDocs);

    unsigned int rng = 42u;
    for (int d = 0; d < numDocs; ++d) {
        std::string name = "doc_" + std::to_string(d);
        names.push_back(name);
        std::ofstream out(corpus.dir / name);
        for (int w = 0; w < wordsPerDoc; ++w) {
            rng = rng * 1664525u + 1013904223u;
            if (w > 0) out << ' ';
            out << VOCAB[rng % vocabCount];
        }
        out << '\n';
    }

    InvertedPageIndex index;
    auto indexStart = std::chrono::steady_clock::now();
    for (int d = 0; d < numDocs; ++d) {
        index.addPage(new PageEntry(names[d], (corpus.dir / names[d]).string(), d));
    }
    auto indexEnd = std::chrono::steady_clock::now();
    double indexMs = std::chrono::duration<double, std::milli>(indexEnd - indexStart).count();
    long long totalTokens = static_cast<long long>(numDocs) * wordsPerDoc;

    auto rankSet = [](const MySet<PageEntry*>& pages, const std::vector<std::string>& q, bool isPhrase) {
        MySet<SearchResult> results;
        for (PageEntry* p : pages) {
            results.addElement(SearchResult(p, p->getRelevanceOfPage(q, isPhrase)));
        }
        MySort sorter;
        return sorter.sortThisList(results).size();
    };

    volatile size_t sink = 0;
    std::vector<double> samples;

    double singleAvg = measureMicros(numQueries, [&](int i) {
        std::vector<std::string> q = {VOCAB[i % 30]};
        sink += rankSet(index.getPagesWhichContainWord(q[0]), q, false);
    }, samples);
    double singleP95 = percentile(samples, 0.95);

    double andAvg = measureMicros(numQueries, [&](int i) {
        std::vector<std::string> q = {VOCAB[i % 15], VOCAB[(i + 7) % 15]};
        sink += rankSet(index.getPagesWhichContainAllWords(q), q, false);
    }, samples);
    double andP95 = percentile(samples, 0.95);

    double orAvg = measureMicros(numQueries, [&](int i) {
        std::vector<std::string> q = {VOCAB[i % 20], VOCAB[(i + 5) % 20]};
        sink += rankSet(index.getPagesWhichContainAnyOfTheseWords(q), q, false);
    }, samples);
    double orP95 = percentile(samples, 0.95);

    double phraseAvg = measureMicros(numQueries, [&](int i) {
        std::vector<std::string> q = {VOCAB[i % 10], VOCAB[(i + 1) % 10]};
        sink += rankSet(index.getPagesWhichContainPhrase(q), q, true);
    }, samples);
    double phraseP95 = percentile(samples, 0.95);
    (void)sink;

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Corpus: " << numDocs << " docs x " << wordsPerDoc << " words ("
              << totalTokens << " tokens, vocab=" << index.getVocabularySize() << ")\n";
    std::cout << "Indexing: " << indexMs << " ms ("
              << (static_cast<double>(totalTokens) / (indexMs / 1000.0)) << " tokens/s)\n";
    std::cout << "Query latency (avg / p95 in us, " << numQueries << " runs each):\n";
    std::cout << "  Single-word : " << singleAvg << " us / " << singleP95 << " us\n";
    std::cout << "  AND (2-term): " << andAvg << " us / " << andP95 << " us\n";
    std::cout << "  OR  (2-term): " << orAvg << " us / " << orP95 << " us\n";
    std::cout << "  Phrase (2)  : " << phraseAvg << " us / " << phraseP95 << " us\n";
    return 0;
}
