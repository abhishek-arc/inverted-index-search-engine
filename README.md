# Inverted-Index Search Engine (C++17)

A C++17 multi-document search engine built around a custom **inverted index**, **height-balanced AVL trees**, and a **separate-chaining hash table**. Supports single-word, boolean (`AND` / `OR`), and exact phrase queries ranked by **positional** ($1/k^2$) relevance.

Based on the "A Small Search Engine" assignment from COL106 (Data Structures, IIT Delhi), implemented in C++ instead of Java.

## Architecture & Data Structures

All core indexing and ranking structures are implemented from scratch without STL associative containers:

| Component | Implementation | Role & Complexity |
|---|---|---|
| `MyLinkedList<T>` | Singly linked list with Rule-of-Five move semantics | $O(1)$ head/tail insertion, $O(n)$ search/removal |
| `MySet<X>` | Deduplicated set supporting `unionWith` & `intersection` | $O(n)$ insert/lookup, $O(n \cdot m)$ intersection, $O((n+m)^2)$ union |
| `AVLTree` | Height-balanced BST (LL/LR/RL/RR rotations) | $O(\log n)$ insert and $O(\log n)$ `findByTermIndex` lookup |
| `WordEntry` | Maps a normalized term to its `AVLTree` of `Position`s | Stores both `wordIndex` (all tokens) and `termIndex` (non-connectors) |
| `MyHashTable` | Separate chaining with base-31 rolling hash & auto-rehash (load $\le 0.75$) | $O(1)$ average word lookup/insertion |
| `PageIndex` & `PageEntry` | Per-document tokenizer, stop-word filter, and index | $O(L \log P)$ to index a document of $L$ tokens, where $P$ is the most positions stored for any one word |
| `InvertedPageIndex` | Corpus-wide index (`word -> (page, position)`) | $O(1)$ average term lookup, $O(\log n)$ per next-word lookup in a phrase |
| `MySort` | Stable merge sort over `SearchResult` | $O(D \log D)$ decreasing-relevance ranking with alphabetical tie-breaking |

### Text Normalization & Phrase Semantics
- **Lowercasing & punctuation:** Tokens are lowercased and split on punctuation (`{}[]<>=().,;'"?#!-:`).
- **Stop words:** 16 connector words (`a, an, the, they, these, this, for, is, are, was, of, or, and, does, will, whose`) are omitted from the index while still advancing `wordIndex` for accurate positional scoring.
- **Canonical forms:** Singular/plural normalization (`stacks -> stack`, `structures -> structure`, `applications -> application`).
- **Connector-aware phrases:** Each `Position` tracks `termIndex` (counting only indexed terms), allowing phrase queries like `"data structures study"` to match `"Data structures is the study"` in $O(k \log n)$ via AVL lookup.

### Relevance Scoring
- Term `w` on page `p`: $\sum 1/k^2$ over all 1-based positions $k$ of `w`.
- `AND` / `OR`: sum of single-word relevances across query terms.
- Phrase: $\sum 1/\ell^2$ over all starting word positions $\ell$ of the phrase.

## Build & Run

### Windows (MinGW / MSYS2 `g++`)
```bat
build.bat                       :: builds search_engine.exe, unit_tests.exe, benchmark.exe
run_tests.bat                   :: runs unit tests and all integration test suites
search_engine.exe tests\full\actions.txt webpages
```

### Linux / macOS (`make` or `CMake`)
```bash
make test                       # build with -Wall -Wextra -Werror and run all unit & integration tests
make asan                       # run unit tests under AddressSanitizer & UndefinedBehaviorSanitizer
make bench                      # run synthetic corpus benchmark
./search_engine [actionsFile] [webpagesDir]
```

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

Pass `-` as `actionsFile` for interactive stdin mode:
```bash
./search_engine - webpages
```

## Supported Actions

| Action | Description |
|---|---|
| `addPage x` | Indexes `webpages/x` into the corpus |
| `queryFindPagesWhichContainWord x` | Ranked pages containing `x` |
| `queryFindPositionsOfWordInAPage x y` | Ascending 1-based word indices of `x` in page `y` |
| `queryFindPagesWhichContainAllWords x1 .. xn` | Ranked `AND` query |
| `queryFindPagesWhichContainAnyOfTheseWords x1 .. xn` | Ranked `OR` query |
| `queryFindPagesWhichContainPhrase x1 .. xn` | Ranked phrase query across non-connector words |

## Benchmark

Synthetic corpus of **1,000 documents × 250 words** (250,000 tokens, 37 unique terms, so almost every query matches almost every document). Compiled with `g++ 16.1.0 -std=c++17 -O2` on Windows; median of 3 runs with 100 queries of each type.

| Measurement | Average | p95 |
|---|---|---|
| Single-word query | 7.4 ms | 10.9 ms |
| `AND` query (2 terms) | 14.5 ms | 18.2 ms |
| `OR` query (2 terms) | 14.7 ms | 18.2 ms |
| Phrase query (2 terms) | 13.3 ms | 16.4 ms |

Indexing takes about 300 ms (~840,000 tokens/s). This includes reading the files, so it can take several seconds when they are not in the disk cache.

Run it with `benchmark.exe [docs] [wordsPerDoc] [queries]` (or `make bench`).

## Limitations

- `MySet` finds duplicates by scanning a linked list, so query time grows roughly with the square of the number of matching pages. A hash-based set would fix this.
- The index is kept in memory only and is rebuilt on every run.

## Project Layout
```
include/              Core headers (AVLTree, MyHashTable, MyLinkedList, MySet, MySort, ...)
src/                  Implementations and CLI driver (main.cpp)
tests/
  unit_tests.cpp      Unit tests for AVL invariants, hash rehashing, sets, tokenization, sorting
  benchmark.cpp       Synthetic corpus throughput & latency benchmark
  assignment4/        Single-word query test suite
  assignment5/        Compound & phrase query test suite
  full/               Full-corpus end-to-end test suite
webpages/             Sample webpage corpus (sources listed in webpages/references)
.github/workflows/    CI pipeline (Make, ASan/UBSan, CMake/CTest)
```
