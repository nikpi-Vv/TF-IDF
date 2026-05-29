#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

// Базовый набор стоп-слов (артикли, предлоги, союзы и т.п.)
const std::unordered_set<std::string> STOP_WORDS = {
    "a", "an", "the", "and", "or", "but", "in", "on", "at", "to",
    "for", "of", "with", "by", "from", "is", "are", "was", "were",
    "be", "been", "being", "have", "has", "had", "do", "does", "did",
    "will", "would", "could", "should", "may", "might", "shall",
    "it", "its", "this", "that", "these", "those", "as", "into",
    "through", "during", "such", "than", "then", "so", "each",
    "between", "both", "about", "which", "when", "where", "how",
    "not", "no", "nor", "up", "out", "over", "under", "again",
    "further", "their", "they", "them", "what", "if", "can", "used",
    "using", "also", "while", "within", "after", "before", "more",
    "most", "other", "some", "all", "any", "only", "same", "very"
};

// Представляет один загруженный документ
struct Document {
    std::string name;                          // имя файла (напр. doc1.txt)
    std::vector<std::string> words;            // все слова после нормализации
    std::unordered_map<std::string, int> freq; // слово -> количество вхождений
};

// Читает список имён файлов из documents.txt
// docsDir — папка, где лежат сами документы
std::vector<std::string> loadDocumentList(const std::string& listFile);

// Загружает все документы; docsDir — путь к папке с файлами
std::vector<Document> loadDocuments(const std::vector<std::string>& names,
                                    const std::string& docsDir);

// Нормализует текст: lowercase + удаление пунктуации, возвращает токены
// Если filterStopWords=true — исключает стоп-слова (для индексации)
std::vector<std::string> tokenize(const std::string& text,
                                  bool filterStopWords = false);
