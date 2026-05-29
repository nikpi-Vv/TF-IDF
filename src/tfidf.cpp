#include "tfidf.h"

#include <cmath>

// ---------- Index ----------

Index::Index(const std::vector<Document>& documents) : docs(documents) {
    // Строим инвертированный индекс
    for (const auto& doc : docs) {
        for (const auto& [word, _] : doc.freq) {
            invertedIndex[word].insert(doc.name);
        }
    }
}

double Index::tf(const std::string& word, const Document& doc) const {
    if (doc.words.empty()) return 0.0;
    auto it = doc.freq.find(word);
    int count = (it != doc.freq.end()) ? it->second : 0;
    return static_cast<double>(count) / static_cast<double>(doc.words.size());
}

double Index::idf(const std::string& word) const {
    int N  = static_cast<int>(docs.size());
    auto it = invertedIndex.find(word);
    int df = (it != invertedIndex.end()) ? static_cast<int>(it->second.size()) : 0;
    if (df == 0) return 0.0;
    return std::log(static_cast<double>(N) / static_cast<double>(df));
}

double Index::tfidf(const std::string& word, const Document& doc) const {
    return tf(word, doc) * idf(word);
}

const Document* Index::findDoc(const std::string& name) const {
    for (const auto& doc : docs) {
        if (doc.name == name) return &doc;
    }
    return nullptr;
}
