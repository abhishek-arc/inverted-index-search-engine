#ifndef TEXT_UTILS_H
#define TEXT_UTILS_H

#include <string>
#include <vector>

// Text-processing rules from the assignment:
//  * every word is converted to lowercase
//  * punctuation { } [ ] < > = ( ) . , ; ' " ? # ! - : is replaced with a space
//  * connector words are not stored, but still count towards word positions
//  * (stack, stacks), (structure, structures), (application, applications) are the same word
namespace text {

bool isConnectorWord(const std::string& lowerWord);

std::string toLower(const std::string& s);

// Lowercases and maps plural forms to their singular form.
std::string normalizeWord(const std::string& word);

// Replaces punctuation with spaces, splits on whitespace and lowercases each token.
// Connector words ARE included (callers need them to count positions).
std::vector<std::string> tokenize(const std::string& line);

// Splits on whitespace only (used for parsing action strings).
std::vector<std::string> splitWhitespace(const std::string& line);

}  // namespace text

#endif
