#ifndef TEXT_UTILS_H
#define TEXT_UTILS_H

#include <string>
#include <vector>

using namespace std;

// Text-processing rules from the assignment:
//  * every word is converted to lowercase
//  * punctuation { } [ ] < > = ( ) . , ; ' " ? # ! - : is replaced with a space
//  * connector words are not stored, but still count towards word positions
//  * (stack, stacks), (structure, structures), (application, applications) are the same word
namespace text {

bool isConnectorWord(const string& lowerWord);

string toLower(const string& s);

// Lowercases and maps plural forms to their singular form.
string normalizeWord(const string& word);

// Replaces punctuation with spaces, splits on whitespace and lowercases each token.
// Connector words ARE included (callers need them to count positions).
vector<string> tokenize(const string& line);

// Splits on whitespace only (used for parsing action strings).
vector<string> splitWhitespace(const string& line);

}  // namespace text

#endif
