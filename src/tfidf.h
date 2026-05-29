#pragma once

#include "document.h"
#include <string>
#include <vector>
#include <unordered_map>
#include <set>

// Индекс хранит предвычисленные данные для быстрых ответов на запросы
struct Index {
    const std::vector<Document>& docs;

    // слово -> множество имён документов, в которых оно встречается
    std::unordered_map<std::string, std::set<std::string>> invertedIndex;

    explicit Index(const std::vector<Document>& documents);

    // TF слова w в документе d
    double tf(const std::string& word, const Document& doc) const;

    // IDF слова w по всей коллекции
    double idf(const std::string& word) const;

    // TF-IDF слова w в документе d
    double tfidf(const std::string& word, const Document& doc) const;

    // Найти документ по имени; возвращает nullptr если не найден
    const Document* findDoc(const std::string& name) const;
};
