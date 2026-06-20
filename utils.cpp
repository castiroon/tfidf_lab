#include "utils.h"
#include <algorithm>
#include <cctype>
#include <sstream>

// Приведение строки к нижнему регистру (используем transform и лямбду, как в требованиях)
std::string toLower(const std::string& s) {
    std::string result = s;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return result;
}

// Удаление знаков препинания
std::string removePunctuation(const std::string& s) {
    std::string result;
    for (char c : s) {
        if (std::isalnum(static_cast<unsigned char>(c)) || 
            std::isspace(static_cast<unsigned char>(c))) {
            result += c;
        }
    }
    return result;
}

// Разбиение текста на слова
std::vector<std::string> tokenize(const std::string& text) {
    std::string cleaned = removePunctuation(text);
    cleaned = toLower(cleaned);
    
    std::istringstream iss(cleaned);
    std::vector<std::string> tokens;
    std::string word;
    
    while (iss >> word) {
        if (!word.empty()) {
            tokens.push_back(word);
        }
    }
    return tokens;
}