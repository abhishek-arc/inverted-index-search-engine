#include "TextUtils.h"

#include <cctype>
#include <sstream>

using namespace std;

namespace text {

namespace {

const char* const CONNECTOR_WORDS[] = {
    "a", "an", "the", "they", "these", "this", "for", "is", "are",
    "was", "of", "or", "and", "does", "will", "whose"
};

const char PUNCTUATION[] = "{}[]<>=().,;'\"?#!-:";

bool isPunctuation(char c) {
    for (const char* p = PUNCTUATION; *p != '\0'; ++p) {
        if (*p == c) return true;
    }
    return false;
}

}  // namespace

bool isConnectorWord(const string& lowerWord) {
    for (const char* w : CONNECTOR_WORDS) {
        if (lowerWord == w) return true;
    }
    return false;
}

string toLower(const string& s) {
    string out = s;
    for (char& c : out) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    return out;
}

string normalizeWord(const string& word) {
    string w = toLower(word);
    if (w == "stacks") return "stack";
    if (w == "structures") return "structure";
    if (w == "applications") return "application";
    return w;
}

vector<string> tokenize(const string& line) {
    string cleaned = line;
    for (char& c : cleaned) {
        if (isPunctuation(c)) c = ' ';
    }
    vector<string> tokens = splitWhitespace(cleaned);
    for (string& t : tokens) t = toLower(t);
    return tokens;
}

vector<string> splitWhitespace(const string& line) {
    vector<string> tokens;
    istringstream in(line);
    string tok;
    while (in >> tok) tokens.push_back(tok);
    return tokens;
}

}  // namespace text
