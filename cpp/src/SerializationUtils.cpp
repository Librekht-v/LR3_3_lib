#include "SerializationUtils.hpp"

#include <algorithm>
#include <sstream>

using namespace std;

namespace {
// ограничение размера при чтении из файла для защиты памяти
const uint64_t kMaxCollectionSize = 10000000ULL;
}

string joinValues(const vector<string>& values) {
    ostringstream out;
    out << "[";
    for (size_t i = 0; i < values.size(); ++i) {
        if (i != 0) {
            out << ", ";
        }
        out << values[i];
    }
    out << "]";
    return out.str();
}

string escapeLine(const string& text) {
    string out;
    out.reserve(text.size());
    for (char ch : text) {
        if (ch == '\\') {
            out += "\\\\";
        } else if (ch == '\n') {
            out += "\\n";
        } else if (ch == '\r') {
            out += "\\r";
        } else {
            out += ch;
        }
    }
    return out;
}

string unescapeLine(const string& text) {
    string out;
    out.reserve(text.size());
    for (size_t i = 0; i < text.size(); ++i) {
        if (text[i] == '\\' && i + 1 < text.size()) {
            char next = text[i + 1];
            if (next == 'n') {
                out += '\n';
                ++i;
                continue;
            }
            if (next == 'r') {
                out += '\r';
                ++i;
                continue;
            }
            if (next == '\\') {
                out += '\\';
                ++i;
                continue;
            }
        }
        out += text[i];
    }
    return out;
}

bool writeBinaryString(ofstream& out, const string& text) {
    uint64_t len = static_cast<uint64_t>(text.size());
    out.write(reinterpret_cast<const char*>(&len), sizeof(len));
    if (len > 0) {
        out.write(text.data(), static_cast<streamsize>(len));
    }
    return out.good();
}

bool readBinaryString(ifstream& in, string& text) {
    uint64_t len = 0;
    in.read(reinterpret_cast<char*>(&len), sizeof(len));
    if (!in.good() || len > kMaxCollectionSize) {
        return false;
    }
    text.assign(static_cast<size_t>(len), '\0');
    if (len > 0) {
        in.read(&text[0], static_cast<streamsize>(len));
        if (!in.good()) {
            return false;
        }
    }
    return true;
}

bool saveStringsText(const string& filename, const vector<string>& items) {
    ofstream out(filename);
    if (!out.is_open()) {
        return false;
    }
    out << items.size() << "\n";
    for (const string& item : items) {
        out << escapeLine(item) << "\n";
    }
    return out.good();
}

bool loadStringsText(const string& filename, vector<string>& items) {
    ifstream in(filename);
    if (!in.is_open()) {
        return false;
    }
    string header;
    if (!getline(in, header)) {
        return false;
    }
    size_t count = 0;
    try {
        size_t pos = 0;
        unsigned long long parsed = stoull(header, &pos);
        if (pos != header.size() || parsed > kMaxCollectionSize) {
            return false;
        }
        count = static_cast<size_t>(parsed);
    } catch (...) {
        return false;
    }

    vector<string> loaded;
    loaded.reserve(count);
    for (size_t i = 0; i < count; ++i) {
        string line;
        if (!getline(in, line)) {
            return false;
        }
        loaded.push_back(unescapeLine(line));
    }
    items = std::move(loaded);
    return true;
}

bool saveStringsBinary(const string& filename, const vector<string>& items) {
    ofstream out(filename, ios::binary);
    if (!out.is_open()) {
        return false;
    }
    uint64_t count = static_cast<uint64_t>(items.size());
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    if (!out.good()) {
        return false;
    }
    bool ok = all_of(items.begin(), items.end(), [&out](const string& item) {
        return writeBinaryString(out, item);
    });
    return ok && out.good();
}

bool loadStringsBinary(const string& filename, vector<string>& items) {
    ifstream in(filename, ios::binary);
    if (!in.is_open()) {
        return false;
    }
    uint64_t count = 0;
    in.read(reinterpret_cast<char*>(&count), sizeof(count));
    if (!in.good() || count > kMaxCollectionSize) {
        return false;
    }
    vector<string> loaded;
    loaded.reserve(static_cast<size_t>(count));
    for (uint64_t i = 0; i < count; ++i) {
        string value;
        if (!readBinaryString(in, value)) {
            return false;
        }
        loaded.push_back(std::move(value));
    }
    items = std::move(loaded);
    return true;
}

bool savePairsText(const string& filename, size_t capacity, const vector<pair<int, string>>& items) {
    ofstream out(filename);
    if (!out.is_open()) {
        return false;
    }
    out << capacity << " " << items.size() << "\n";
    for (const auto& entry : items) {
        out << entry.first << " " << escapeLine(entry.second) << "\n";
    }
    return out.good();
}

bool loadPairsText(const string& filename, size_t& capacity, vector<pair<int, string>>& items) {
    ifstream in(filename);
    if (!in.is_open()) {
        return false;
    }
    unsigned long long cap = 0;
    unsigned long long count = 0;
    if (!(in >> cap >> count)) {
        return false;
    }
    if (cap < 2 || cap > kMaxCollectionSize || count > cap) {
        return false;
    }
    string restOfHeader;
    getline(in, restOfHeader);

    vector<pair<int, string>> loaded;
    loaded.reserve(static_cast<size_t>(count));
    for (unsigned long long i = 0; i < count; ++i) {
        string line;
        if (!getline(in, line)) {
            return false;
        }
        size_t spacePos = line.find(' ');
        if (spacePos == string::npos) {
            return false;
        }
        try {
            size_t pos = 0;
            int key = stoi(line.substr(0, spacePos), &pos);
            if (pos != spacePos) {
                return false;
            }
            string val = unescapeLine(line.substr(spacePos + 1));
            loaded.emplace_back(key, std::move(val));
        } catch (...) {
            return false;
        }
    }
    capacity = static_cast<size_t>(cap);
    items = std::move(loaded);
    return true;
}

bool savePairsBinary(const string& filename, size_t capacity, const vector<pair<int, string>>& items) {
    ofstream out(filename, ios::binary);
    if (!out.is_open()) {
        return false;
    }
    uint64_t cap = static_cast<uint64_t>(capacity);
    uint64_t count = static_cast<uint64_t>(items.size());
    out.write(reinterpret_cast<const char*>(&cap), sizeof(cap));
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    if (!out.good()) {
        return false;
    }
    for (const auto& entry : items) {
        int32_t key = static_cast<int32_t>(entry.first);
        out.write(reinterpret_cast<const char*>(&key), sizeof(key));
        if (!out.good() || !writeBinaryString(out, entry.second)) {
            return false;
        }
    }
    return out.good();
}

bool loadPairsBinary(const string& filename, size_t& capacity, vector<pair<int, string>>& items) {
    ifstream in(filename, ios::binary);
    if (!in.is_open()) {
        return false;
    }
    uint64_t cap = 0;
    uint64_t count = 0;
    in.read(reinterpret_cast<char*>(&cap), sizeof(cap));
    in.read(reinterpret_cast<char*>(&count), sizeof(count));
    if (!in.good() || cap < 2 || cap > kMaxCollectionSize || count > cap) {
        return false;
    }
    vector<pair<int, string>> loaded;
    loaded.reserve(static_cast<size_t>(count));
    for (uint64_t i = 0; i < count; ++i) {
        int32_t key = 0;
        in.read(reinterpret_cast<char*>(&key), sizeof(key));
        if (!in.good()) {
            return false;
        }
        string val;
        if (!readBinaryString(in, val)) {
            return false;
        }
        loaded.emplace_back(static_cast<int>(key), std::move(val));
    }
    capacity = static_cast<size_t>(cap);
    items = std::move(loaded);
    return true;
}
