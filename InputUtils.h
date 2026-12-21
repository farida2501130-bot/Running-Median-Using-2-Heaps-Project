#pragma once

#include <string>
#include <limits>

using namespace std;

inline string trim(const string& s) {
    size_t first = s.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = s.find_last_not_of(" \t\r\n");
    return s.substr(first, last - first + 1);
}

inline bool isValidInteger(const string& text) {
    if (text.empty()) return false;

    size_t start = (text[0] == '-' || text[0] == '+') ? 1 : 0;
    if (start == text.size()) return false;

    for (size_t i = start; i < text.size(); i++)
        if (text[i] < '0' || text[i] > '9') return false;

    try {
        long long v = stoll(text);
        return v >= numeric_limits<int>::min() &&
            v <= numeric_limits<int>::max();
    }
    catch (const exception&) {
        return false;
    }
}
