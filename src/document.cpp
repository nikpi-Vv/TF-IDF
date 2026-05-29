#include "document.h"

#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <stdexcept>

// ---------- tokenize ----------

std::vector<std::string> tokenize(const std::string& text, bool filterStopWords) {
    std::vector<std::string> tokens;

    // Приводим весь текст к нижнему регистру
    std::string lower;
    lower.resize(text.size());
    std::transform(text.begin(), text.end(), lower.begin(),
                   [](unsigned char c) { return std::tolower(c); });

    // Разбиваем по пробелам
    std::istringstream iss(lower);
    std::string token;
    while (iss >> token) {
        // Удаляем знаки препинания с обоих концов токена
        auto isAlpha = [](unsigned char c) { return std::isalpha(c); };
        auto start = std::find_if(token.begin(), token.end(), isAlpha);
        auto end   = std::find_if(token.rbegin(), token.rend(), isAlpha).base();

        if (start < end) {
            std::string word(start, end);
            if (filterStopWords && STOP_WORDS.count(word)) continue;
            tokens.push_back(std::move(word));
        }
    }
    return tokens;
}

// ---------- loadDocumentList ----------

std::vector<std::string> loadDocumentList(const std::string& listFile) {
    std::ifstream in(listFile);
    if (!in.is_open()) {
        throw std::runtime_error("Cannot open document list: " + listFile);
    }

    std::vector<std::string> names;
    std::string line;
    while (std::getline(in, line)) {
        // Убираем возможный \r (Windows line endings)
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!line.empty()) names.push_back(line);
    }
    return names;
}

// ---------- loadDocuments ----------

std::vector<Document> loadDocuments(const std::vector<std::string>& names,
                                    const std::string& docsDir) {
    std::vector<Document> docs;
    docs.reserve(names.size());

    for (const auto& name : names) {
        std::string path = docsDir.empty() ? name : docsDir + "/" + name;
        std::ifstream in(path);
        if (!in.is_open()) {
            throw std::runtime_error("Cannot open document: " + path);
        }

        std::string text((std::istreambuf_iterator<char>(in)),
                          std::istreambuf_iterator<char>());

        Document doc;
        doc.name  = name;
        doc.words = tokenize(text, /*filterStopWords=*/true);

        // Строим частотный словарь
        for (const auto& w : doc.words) {
            doc.freq[w]++;
        }

        docs.push_back(std::move(doc));
    }
    return docs;
}
