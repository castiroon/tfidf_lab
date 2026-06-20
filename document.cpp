#include "document.h"
#include "utils.h"
#include <fstream>
#include <iostream>

// Функция для чтения списка имен файлов из documents.txt
std::vector<std::string> loadDocumentList(const std::string& filename) {
    std::vector<std::string> docNames;
    std::ifstream file(filename);
    
    if (!file.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл " << filename << std::endl;
        return docNames;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        // Убираем лишние пробелы и переносы строк по краям
        size_t start = line.find_first_not_of(" \t\r\n");
        size_t end = line.find_last_not_of(" \t\r\n");
        if (start != std::string::npos) {
            docNames.push_back(line.substr(start, end - start + 1));
        }
    }
    file.close();
    return docNames;
}

// Функция для загрузки и обработки одного текстового документа
Document loadDocument(const std::string& filename) {
    Document doc;
    doc.name = filename;
    doc.totalWords = 0;

    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка: не удалось открыть документ " << filename << std::endl;
        return doc;
    }

    // Читаем весь файл целиком в одну строку
    std::string content((std::istreambuf_iterator<char>(file)),
                        std::istreambuf_iterator<char>());
    file.close();

    // Используем нашу функцию tokenize из utils.cpp
    doc.words = tokenize(content);
    doc.totalWords = doc.words.size();

    // Заполняем карту частот слов и множество уникальных слов
    for (const std::string& w : doc.words) {
        doc.wordCount[w]++;
        doc.uniqueWords.insert(w);
    }

    return doc;
}