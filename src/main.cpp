#include "document.h"
#include "tfidf.h"
#include "query.h"

#include <iostream>
#include <string>

/*
  Использование:
    ./tfidf                           — интерактивный режим
    ./tfidf -f queries.txt            — пакетный режим из файла
    ./tfidf -d path/to/docs           — указать папку с документами (по умолчанию: docs)
    ./tfidf -l documents.txt          — указать список документов (по умолчанию: documents.txt)

  Флаги можно комбинировать:
    ./tfidf -d docs -l documents.txt -f queries.txt
*/

int main(int argc, char* argv[]) {
    std::string listFile  = "documents.txt";
    std::string docsDir   = "docs";
    std::string queryFile = "";
    bool interactiveMode  = true;

    // Разбор аргументов командной строки
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-f" && i + 1 < argc) {
            queryFile     = argv[++i];
            interactiveMode = false;
        } else if (arg == "-d" && i + 1 < argc) {
            docsDir = argv[++i];
        } else if (arg == "-l" && i + 1 < argc) {
            listFile = argv[++i];
        } else {
            std::cerr << "Unknown argument: " << arg << "\n"
                      << "Usage: ./tfidf [-d docsDir] [-l listFile] [-f queryFile]\n";
            return 1;
        }
    }

    try {
        auto names = loadDocumentList(listFile);
        auto docs  = loadDocuments(names, docsDir);
        Index index(docs);

        std::cout << "Loaded " << docs.size() << " document(s).\n\n";

        if (interactiveMode) {
            runInteractive(index);
        } else {
            runFile(queryFile, index);
        }

    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
