#pragma once

#include <cstdint>
#include <fstream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

string joinValues(const vector<string>& values);
string escapeLine(const string& text);
string unescapeLine(const string& text);
bool writeBinaryString(ofstream& out, const string& text);
bool readBinaryString(ifstream& in, string& text);
bool saveStringsText(const string& filename, const vector<string>& items);
bool loadStringsText(const string& filename, vector<string>& items);
bool saveStringsBinary(const string& filename, const vector<string>& items);
bool loadStringsBinary(const string& filename, vector<string>& items);
bool savePairsText(const string& filename, size_t capacity, const vector<pair<int, string>>& items);
bool loadPairsText(const string& filename, size_t& capacity, vector<pair<int, string>>& items);
bool savePairsBinary(const string& filename, size_t capacity, const vector<pair<int, string>>& items);
bool loadPairsBinary(const string& filename, size_t& capacity, vector<pair<int, string>>& items);
