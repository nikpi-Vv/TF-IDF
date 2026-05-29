#pragma once

#include "tfidf.h"
#include <string>
#include <vector>
#include <iostream>

// Обрабатывает одну строку запроса и выводит результат в out
// Возвращает false если запрос некорректный
bool handleQuery(const std::string& line, const Index& index, std::ostream& out);

// Запускает интерактивный режим (читает запросы из stdin)
void runInteractive(const Index& index);

// Запускает пакетный режим (читает запросы из файла)
void runFile(const std::string& queryFile, const Index& index);
