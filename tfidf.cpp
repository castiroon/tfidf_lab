#include "tfidf.h"
#include <cmath>

// Вычисление Term Frequency (TF)
double computeTF(const std::string& word, const Document& doc) {
    if (doc.totalWords == 0) return 0.0;
    
    // Ищем слово в карте частот
    auto it = doc.wordCount.find(word);
    int count = (it != doc.wordCount.end()) ? it->second : 0;
    
    // Формула: count(w, d) / |d|
    return static_cast<double>(count) / doc.totalWords;
}

// Вычисление Inverse Document Frequency (IDF)
double computeIDF(const std::string& word, const std::vector<Document>& documents) {
    int N = documents.size();
    if (N == 0) return 0.0;

    int df = 0;
    // Считаем, в скольких документах встречается слово
    for (const auto& doc : documents) {
        if (doc.uniqueWords.count(word) > 0) {
            df++;
        }
    }

    if (df == 0) return 0.0;
    
    // Формула: log(N / df(w))
    return std::log(static_cast<double>(N) / df);
}

// Вычисление TF-IDF
double computeTFIDF(const std::string& word, const Document& doc,
                    const std::vector<Document>& documents) {
    // Формула: TF(w, d) * IDF(w)
    return computeTF(word, doc) * computeIDF(word, documents);
}