#include "queries.h"
#include "tfidf.h"
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <cmath>

// 1. Статистика по слову (WORD <word>)
void queryWord(const std::string& word, const std::vector<Document>& documents) {
    std::string w = toLower(word);
    int N = documents.size();
    int df = 0;
    std::vector<std::string> appearsIn;

    for (const auto& doc : documents) {
        if (doc.uniqueWords.count(w) > 0) {
            df++;
            appearsIn.push_back(doc.name);
        }
    }

    double idf = (df > 0) ? std::log(static_cast<double>(N) / df) : 0.0;

    std::cout << "Word: " << w << std::endl;
    std::cout << "Documents total: " << N << std::endl;
    std::cout << "Documents with word: " << df << std::endl;
    std::cout << "IDF: " << idf << std::endl;
    std::cout << "Appears in:" << std::endl;
    for (const std::string& name : appearsIn) {
        std::cout << "- " << name << std::endl;
    }
}

// 2. Статистика слова в документе (WORD_IN_DOC <word> <document>)
void queryWordInDoc(const std::string& word, const std::string& docName,
                    const std::vector<Document>& documents) {
    std::string w = toLower(word);

    const Document* doc = nullptr;
    for (const auto& d : documents) {
        if (d.name == docName) {
            doc = &d;
            break;
        }
    }

    if (!doc) {
        std::cout << "Document not found: " << docName << std::endl;
        return;
    }

    auto it = doc->wordCount.find(w);
    int count = (it != doc->wordCount.end()) ? it->second : 0;
    double tf = computeTF(w, *doc);
    double tfidf = computeTFIDF(w, *doc, documents);

    std::cout << "Word: " << w << std::endl;
    std::cout << "Document: " << docName << std::endl;
    std::cout << "Count: " << count << std::endl;
    std::cout << "TF: " << tf << std::endl;
    std::cout << "TF-IDF: " << tfidf << std::endl;
}

// 3. Статистика по документу (DOC <document>)
void queryDoc(const std::string& docName, const std::vector<Document>& documents) {
    const Document* doc = nullptr;
    for (const auto& d : documents) {
        if (d.name == docName) {
            doc = &d;
            break;
        }
    }

    if (!doc) {
        std::cout << "Document not found: " << docName << std::endl;
        return;
    }

    std::cout << "Document: " << docName << std::endl;
    std::cout << "Total words: " << doc->totalWords << std::endl;
    std::cout << "Unique words: " << doc->uniqueWords.size() << std::endl;

    // Вычисляем TF-IDF для всех уникальных слов
    std::vector<std::pair<std::string, double>> wordTFIDF;
    for (const std::string& w : doc->uniqueWords) {
        double tfidf = computeTFIDF(w, *doc, documents);
        wordTFIDF.push_back({w, tfidf});
    }

    // Сортировка по убыванию TF-IDF с использованием лямбда-функции (требование лабы)
    std::sort(wordTFIDF.begin(), wordTFIDF.end(),
         [](const std::pair<std::string, double>& a, const std::pair<std::string, double>& b) {
             return a.second > b.second;
         });

    std::cout << "Top words:" << std::endl;
    int limit = std::min(5, (int)wordTFIDF.size());
    for (int i = 0; i < limit; i++) {
        std::cout << (i + 1) << ". " << wordTFIDF[i].first
                  << " (" << wordTFIDF[i].second << ")" << std::endl;
    }
}

// 4. Поиск документа (QUERY <word1> <word2> ...)
void querySearch(const std::vector<std::string>& words,
                 const std::vector<Document>& documents) {
    std::vector<std::string> queryWords;
    for (const std::string& w : words) {
        queryWords.push_back(toLower(w));
    }

    // Для каждого документа считаем сумму TF-IDF по всем словам запроса
    std::vector<std::pair<std::string, double>> docScores;

    for (const auto& doc : documents) {
        double score = 0.0;
        for (const std::string& w : queryWords) {
            score += computeTFIDF(w, doc, documents);
        }
        docScores.push_back({doc.name, score});
    }

    // Сортировка документов по убыванию релевантности (лямбда-функция)
    std::sort(docScores.begin(), docScores.end(),
         [](const std::pair<std::string, double>& a, const std::pair<std::string, double>& b) {
             return a.second > b.second;
         });

    std::cout << "Query: ";
    for (size_t i = 0; i < queryWords.size(); i++) {
        if (i > 0) std::cout << " ";
        std::cout << queryWords[i];
    }
    std::cout << std::endl;
    std::cout << "Results:" << std::endl;

    for (size_t i = 0; i < docScores.size(); i++) {
        std::cout << (i + 1) << ". " << docScores[i].first
                  << " (" << docScores[i].second << ")" << std::endl;
    }
}