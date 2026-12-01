#pragma once

#include <cstdint>
#include <fstream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

// объединение строковых значений в читаемый вид
string joinValues(const vector<string>& values);

// экранирование управляющих символов для текстового формата
string escapeLine(const string& text);

// восстановление строки после текстового формата
string unescapeLine(const string& text);

// запись строки в бинарный поток
bool writeBinaryString(ofstream& out, const string& text);

// чтение строки из бинарного потока с проверкой длины
bool readBinaryString(ifstream& in, string& text);

// сохранение списка строк в текстовый файл
bool saveStringsText(const string& filename, const vector<string>& items);

// загрузка списка строк из текстового файла
bool loadStringsText(const string& filename, vector<string>& items);

// сохранение списка строк в бинарный файл
bool saveStringsBinary(const string& filename, const vector<string>& items);

// загрузка списка строк из бинарного файла
bool loadStringsBinary(const string& filename, vector<string>& items);

// сохранение пар ключ-значение и вместимости в текстовый файл
bool savePairsText(const string& filename, size_t capacity, const vector<pair<int, string>>& items);

// загрузка пар ключ-значение и вместимости из текстового файла
bool loadPairsText(const string& filename, size_t& capacity, vector<pair<int, string>>& items);

// сохранение пар ключ-значение и вместимости в бинарный файл
bool savePairsBinary(const string& filename, size_t capacity, const vector<pair<int, string>>& items);

// загрузка пар ключ-значение и вместимости из бинарного файла
bool loadPairsBinary(const string& filename, size_t& capacity, vector<pair<int, string>>& items);
