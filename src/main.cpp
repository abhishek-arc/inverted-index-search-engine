// CLI driver for the search engine.
//
// Usage:
//   search_engine [actionsFile] [webpagesDir]
//
//   actionsFile : file with one action per line   (default: actions.txt)
//                 pass "-" to type actions interactively / pipe them via stdin
//   webpagesDir : folder containing the webpages   (default: webpages)

#include <fstream>
#include <iostream>
#include <string>
#include "SearchEngine.h"

using namespace std;

static void runActions(istream& in, SearchEngine& engine) {
    string line;
    while (getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();   // tolerate Windows line endings
        engine.performAction(line);
    }
}

int main(int argc, char* argv[]) {
    string actionsFile = argc > 1 ? argv[1] : "actions.txt";
    string webpagesDir = argc > 2 ? argv[2] : "webpages";

    SearchEngine engine(webpagesDir, cout);

    if (actionsFile == "-") {
        runActions(cin, engine);
        return 0;
    }

    ifstream in(actionsFile);
    if (!in) {
        cerr << "Could not open actions file: " << actionsFile << "\n";
        return 1;
    }
    runActions(in, engine);
    return 0;
}
