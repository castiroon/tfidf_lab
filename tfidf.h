#ifndef TFIDF_H
#define TFIDF_H

#include "document.h"
#include <string>
#include <vector>

double computeTF(const std::string& word, const Document& doc);
double computeIDF(const std::string& word, const std::vector<Document>& documents);
double computeTFIDF(const std::string& word, const Document& doc,
                    const std::vector<Document>& documents);

#endif