#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "document.h"
#include "queries.h"

int main() {
    // 1. Загружаем список документов из файла documents.txt
    std::vector<std::string> docNames = loadDocumentList("documents.txt");
    
    if (docNames.empty()) {
        std::cerr << "Список документов пуст или файл documents.txt не найден." << std::endl;
        return 1;
    }

    // 2. Загружаем и обрабатываем каждый документ
    std::vector<Document> documents;
    for (const std::string& name : docNames) {
        Document doc = loadDocument(name);
        documents.push_back(doc);
    }

    std::cout << "Успешно загружено документов: " << documents.size() << std::endl;
    std::cout << "Введите запрос (WORD, WORD_IN_DOC, DOC, QUERY) или 'exit' для выхода:" << std::endl;

    // 3. Цикл обработки запросов пользователя
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.empty()) continue;

        // Убираем пробелы по краям строки
        size_t start = line.find_first_not_of(" \t");
        size_t end = line.find_last_not_of(" \t\r\n");
        if (start == std::string::npos) continue;
        line = line.substr(start, end - start + 1);

        // Команда выхода
        if (line == "exit" || line == "quit") {
            std::cout << "Выход из программы." << std::endl;
            break;
        }

        std::istringstream iss(line);
        std::string queryType;
        iss >> queryType;

        // Обработка разных типов запросов
        if (queryType == "WORD") {
            std::string word;
            if (iss >> word) {
                queryWord(word, documents);
            } else {
                std::cout << "Ошибка: укажите слово. Формат: WORD <word>" << std::endl;
            }
        }
        else if (queryType == "WORD_IN_DOC") {
            std::string word, docName;
            if (iss >> word >> docName) {
                queryWordInDoc(word, docName, documents);
            } else {
                std::cout << "Ошибка: укажите слово и документ. Формат: WORD_IN_DOC <word> <document>" << std::endl;
            }
        }
        else if (queryType == "DOC") {
            std::string docName;
            if (iss >> docName) {
                queryDoc(docName, documents);
            } else {
                std::cout << "Ошибка: укажите документ. Формат: DOC <document>" << std::endl;
            }
        }
        else if (queryType == "QUERY") {
            std::vector<std::string> words;
            std::string w;
            while (iss >> w) {
                words.push_back(w);
            }
            if (!words.empty()) {
                querySearch(words, documents);
            } else {
                std::cout << "Ошибка: укажите слова запроса. Формат: QUERY <word1> <word2> ..." << std::endl;
            }
        }
        else {
            std::cout << "Неизвестная команда: " << queryType << std::endl;
            std::cout << "Доступные команды: WORD, WORD_IN_DOC, DOC, QUERY, exit" << std::endl;
        }

        std::cout << std::endl;
    }

    return 0;
}