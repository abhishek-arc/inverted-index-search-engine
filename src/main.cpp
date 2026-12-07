// CLI driver for the search engine.
//
// Usage:
//   search_engine [--bm25] [actionsFile] [webpagesDir]
//
//   --bm25      : rank results using Okapi BM25 instead of positional (1/k^2) relevance
//   actionsFile : file with one action per line   (default: actions.txt)
//                 pass "-" to type actions interactively / pipe them via stdin
//   webpagesDir : folder containing the webpages   (default: webpages)

#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "SearchEngine.h"

static void runActions(std::istream& in, SearchEngine& engine) {
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();   // tolerate Windows line endings
        engine.performAction(line);
    }
}

int main(int argc, char* argv[]) {
    ScoringMode mode = ScoringMode::Positional;
    std::vector<std::string> positional;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--bm25") {
            mode = ScoringMode::BM25;
        } else if (arg == "--positional") {
            mode = ScoringMode::Positional;
        } else {
            positional.push_back(arg);
        }
    }

    std::string actionsFile = positional.size() > 0 ? positional[0] : "actions.txt";
    std::string webpagesDir = positional.size() > 1 ? positional[1] : "webpages";

    SearchEngine engine(webpagesDir, std::cout, mode);

    if (actionsFile == "-") {
        runActions(std::cin, engine);
        return 0;
    }

    std::ifstream in(actionsFile);
    if (!in) {
        std::cerr << "Could not open actions file: " << actionsFile << "\n";
        return 1;
    }
    runActions(in, engine);
    return 0;
}
