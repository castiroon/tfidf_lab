#ifndef DOCUMENT_H
#define DOCUMENT_H

#include <string>
#include <vector>
#include <unordered_map>
#include <set>

struct Document {
    std::string name;
    std::vector<std::string> words;
    std::unordered_map<std::string, int> wordCount;
    int totalWords;
    std::set<std::string> uniqueWords;
};

std::vector<std::string> loadDocumentList(const std::string& filename);
Document loadDocument(const std::string& filename);

#endif