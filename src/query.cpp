#include "query.h"
#include "document.h"

#include <sstream>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <vector>

// ---------- вспомогательные функции вывода ----------

static void queryWord(const std::string& word, const Index& index, std::ostream& out) {
    auto it = index.invertedIndex.find(word);
    int df  = (it != index.invertedIndex.end()) ? static_cast<int>(it->second.size()) : 0;

    out << "Word: " << word << "\n"
        << "Documents total: " << index.docs.size() << "\n"
        << "Documents with word: " << df << "\n"
        << std::fixed << std::setprecision(4)
        << "IDF: " << index.idf(word) << "\n";

    if (df > 0) {
        out << "Appears in:\n";
        for (const auto& docName : it->second) {
            out << "  - " << docName << "\n";
        }
    }
}

static void queryWordInDoc(const std::string& word, const std::string& docName,
                           const Index& index, std::ostream& out) {
    const Document* doc = index.findDoc(docName);
    if (!doc) {
        out << "Error: document '" << docName << "' not found.\n";
        return;
    }

    auto it    = doc->freq.find(word);
    int  count = (it != doc->freq.end()) ? it->second : 0;
    double tfVal    = index.tf(word, *doc);
    double tfidfVal = index.tfidf(word, *doc);

    out << "Word: " << word << "\n"
        << "Document: " << docName << "\n"
        << "Count: " << count << "\n"
        << std::fixed << std::setprecision(4)
        << "TF: " << tfVal << "\n"
        << "TF-IDF: " << tfidfVal << "\n";
}

static void queryDoc(const std::string& docName, const Index& index, std::ostream& out) {
    const Document* doc = index.findDoc(docName);
    if (!doc) {
        out << "Error: document '" << docName << "' not found.\n";
        return;
    }

    // Уникальные слова — извлекаем ключи из freq с помощью std::transform
    std::vector<std::string> uniqueWords(doc->freq.size());
    std::transform(doc->freq.begin(), doc->freq.end(), uniqueWords.begin(),
                   [](const auto& pair) { return pair.first; });

    // Сортируем по TF-IDF убыванию
    std::sort(uniqueWords.begin(), uniqueWords.end(),
              [&](const std::string& a, const std::string& b) {
                  return index.tfidf(a, *doc) > index.tfidf(b, *doc);
              });

    out << "Document: " << docName << "\n"
        << "Total words: " << doc->words.size() << "\n"
        << "Unique words: " << doc->freq.size() << "\n"
        << "Top words:\n";

    int limit = std::min(5, static_cast<int>(uniqueWords.size()));
    for (int i = 0; i < limit; ++i) {
        out << std::fixed << std::setprecision(4)
            << "  " << (i + 1) << ". " << uniqueWords[i]
            << " (" << index.tfidf(uniqueWords[i], *doc) << ")\n";
    }
}

static void querySearch(const std::vector<std::string>& queryWords,
                        const Index& index, std::ostream& out) {
    // Вычисляем суммарный TF-IDF score для каждого документа через std::transform
    std::vector<std::pair<std::string, double>> scores(index.docs.size());
    std::transform(index.docs.begin(), index.docs.end(), scores.begin(),
                   [&](const Document& doc) {
                       double score = 0.0;
                       for (const auto& w : queryWords) {
                           score += index.tfidf(w, doc);
                       }
                       return std::make_pair(doc.name, score);
                   });

    // Убираем документы с нулевым score
    scores.erase(
        std::remove_if(scores.begin(), scores.end(),
                       [](const auto& p) { return p.second == 0.0; }),
        scores.end());

    std::sort(scores.begin(), scores.end(),
              [](const auto& a, const auto& b) { return a.second > b.second; });

    out << "Query:";
    for (const auto& w : queryWords) out << " " << w;
    out << "\nResults:\n";

    if (scores.empty()) {
        out << "  (no results)\n";
        return;
    }
    for (int i = 0; i < static_cast<int>(scores.size()); ++i) {
        out << std::fixed << std::setprecision(4)
            << "  " << (i + 1) << ". " << scores[i].first
            << " (" << scores[i].second << ")\n";
    }
}

// ---------- handleQuery ----------

bool handleQuery(const std::string& line, const Index& index, std::ostream& out) {
    std::istringstream iss(line);
    std::string cmd;
    if (!(iss >> cmd)) return false; // пустая строка

    if (cmd == "WORD") {
        std::string word;
        if (!(iss >> word)) {
            out << "Error: WORD requires an argument.\n";
            return false;
        }
        // нормализуем слово так же, как при индексации
        auto tokens = tokenize(word);
        if (tokens.empty()) {
            out << "Error: invalid word.\n";
            return false;
        }
        queryWord(tokens[0], index, out);

    } else if (cmd == "WORD_IN_DOC") {
        std::string word, docName;
        if (!(iss >> word >> docName)) {
            out << "Error: WORD_IN_DOC requires <word> <document>.\n";
            return false;
        }
        auto tokens = tokenize(word);
        if (tokens.empty()) {
            out << "Error: invalid word.\n";
            return false;
        }
        queryWordInDoc(tokens[0], docName, index, out);

    } else if (cmd == "DOC") {
        std::string docName;
        if (!(iss >> docName)) {
            out << "Error: DOC requires a document name.\n";
            return false;
        }
        queryDoc(docName, index, out);

    } else if (cmd == "QUERY") {
        std::vector<std::string> queryWords;
        std::string w;
        while (iss >> w) {
            auto tokens = tokenize(w);
            for (auto& t : tokens) queryWords.push_back(t);
        }
        if (queryWords.empty()) {
            out << "Error: QUERY requires at least one word.\n";
            return false;
        }
        querySearch(queryWords, index, out);

    } else {
        out << "Error: unknown command '" << cmd << "'.\n";
        return false;
    }

    out << "\n"; // разделитель между запросами
    return true;
}

// ---------- runInteractive ----------

void runInteractive(const Index& index) {
    std::cout << "TF-IDF Search Engine\n"
              << "Commands: WORD <w>  |  WORD_IN_DOC <w> <doc>  |  DOC <doc>  |  QUERY <w1> ...\n"
              << "Type 'exit' to quit.\n\n";

    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;
        if (line == "exit" || line == "quit") break;
        if (line.empty()) continue;
        handleQuery(line, index, std::cout);
    }
}

// ---------- runFile ----------

void runFile(const std::string& queryFile, const Index& index) {
    std::ifstream in(queryFile);
    if (!in.is_open()) {
        std::cerr << "Error: cannot open query file: " << queryFile << "\n";
        return;
    }

    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == '#') continue; // пропускаем комментарии
        std::cout << ">> " << line << "\n";
        handleQuery(line, index, std::cout);
    }
}
