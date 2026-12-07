#include "TextUtils.h"

#include <cctype>
#include <sstream>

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

bool isConnectorWord(const std::string& lowerWord) {
    for (const char* w : CONNECTOR_WORDS) {
        if (lowerWord == w) return true;
    }
    return false;
}

std::string toLower(const std::string& s) {
    std::string out = s;
    for (char& c : out) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return out;
}

std::string normalizeWord(const std::string& word) {
    std::string w = toLower(word);
    if (w == "stacks") return "stack";
    if (w == "structures") return "structure";
    if (w == "applications") return "application";
    return w;
}

std::vector<std::string> tokenize(const std::string& line) {
    std::string cleaned = line;
    for (char& c : cleaned) {
        if (isPunctuation(c)) c = ' ';
    }
    std::vector<std::string> tokens = splitWhitespace(cleaned);
    for (std::string& t : tokens) t = toLower(t);
    return tokens;
}

std::vector<std::string> splitWhitespace(const std::string& line) {
    std::vector<std::string> tokens;
    std::istringstream in(line);
    std::string tok;
    while (in >> tok) tokens.push_back(tok);
    return tokens;
}

}  // namespace text
