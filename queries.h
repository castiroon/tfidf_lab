#ifndef QUERIES_H
#define QUERIES_H

#include "document.h"
#include "utils.h"
#include <vector>
#include <string>

void queryWord(const std::string& word, const std::vector<Document>& documents);
void queryWordInDoc(const std::string& word, const std::string& docName,
                    const std::vector<Document>& documents);
void queryDoc(const std::string& docName, const std::vector<Document>& documents);
void querySearch(const std::vector<std::string>& words,
                 const std::vector<Document>& documents);

#endif