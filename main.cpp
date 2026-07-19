#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cctype>
#include <iomanip>

using namespace std;

string clean_word(const string& w) {
    string res;
    for (char c : w) {
        if (isalnum((unsigned char)c)) {
            res += (char)tolower((unsigned char)c);
        }
    }
    return res;
}

int main(int argc, char* argv[]) {
    string input_data;

    if (argc < 2) {
        char ch;
        while (cin.get(ch)) {
            input_data += ch;
        }
    } else {
        string path = argv[1];
        if (path == "-h" || path == "--help") {
            cout << "Usage: text_analyzer [file_path]\n";
            return 0;
        }
        ifstream file(path, ios::binary);
        if (!file.is_open()) {
            cerr << "Error: cannot open file " << path << "\n";
            return 1;
        }
        stringstream buf;
        buf << file.rdbuf();
        input_data = buf.str();
    }

    size_t lines = 0;
    size_t words = 0;
    size_t chars_raw = input_data.length();
    size_t chars_ns = 0;
    size_t sentences = 0;
    unordered_map<string, size_t> freqs;

    string cur;
    bool in_word = false;
    bool last_was_boundary = false;

    for (char c : input_data) {
        if (c == '\n') lines++;
    }
    if (!input_data.empty() && input_data.back() != '\n') {
        lines++;
    }

    for (char c : input_data) {
        if (!isspace((unsigned char)c)) {
            chars_ns++;
        }

        if (isalnum((unsigned char)c) || c == '\'' || c == '-') {
            cur += c;
            in_word = true;
        } else {
            if (in_word) {
                string cleaned = clean_word(cur);
                if (!cleaned.empty()) {
                    words++;
                    freqs[cleaned]++;
                }
                cur.clear();
                in_word = false;
            }
        }

        if (c == '.' || c == '!' || c == '?') {
            if (!last_was_boundary) {
                sentences++;
                last_was_boundary = true;
            }
        } else if (!isspace((unsigned char)c)) {
            last_was_boundary = false;
        }
    }

    if (in_word) {
        string cleaned = clean_word(cur);
        if (!cleaned.empty()) {
            words++;
            freqs[cleaned]++;
        }
    }

    if (words > 0 && sentences == 0) {
        sentences = 1;
    }

    double avg_w_len = 0.0;
    double avg_s_len = 0.0;

    if (words > 0) {
        size_t total_word_chars = 0;
        for (auto const& [w, count] : freqs) {
            total_word_chars += w.length() * count;
        }
        avg_w_len = (double)total_word_chars / words;
        avg_s_len = (double)words / (sentences > 0 ? sentences : 1);
    }

    vector<pair<string, size_t>> sorted(freqs.begin(), freqs.end());
    sort(sorted.begin(), sorted.end(), [](auto const& a, auto const& b) {
        if (a.second == b.second) return a.first < b.first;
        return a.second > b.second;
    });

    cout << "------------------------------------------\n";
    cout << "             TEXT STATS\n";
    cout << "------------------------------------------\n";
    cout << "  Lines:             " << lines << "\n";
    cout << "  Words:             " << words << "\n";
    cout << "  Sentences:         " << sentences << "\n";
    cout << "  Chars (raw):       " << chars_raw << "\n";
    cout << "  Chars (no-space):  " << chars_ns << "\n";
    cout << "  Avg Word Length:   " << fixed << setprecision(2) << avg_w_len << "\n";
    cout << "  Avg Sentence:      " << fixed << setprecision(2) << avg_s_len << " words\n";
    cout << "------------------------------------------\n";
    cout << "             TOP 10 WORDS\n";
    cout << "------------------------------------------\n";

    size_t limit = min(sorted.size(), (size_t)10);
    if (limit == 0) {
        cout << "  No words analyzed.\n";
    } else {
        for (size_t i = 0; i < limit; ++i) {
            cout << "  " << left << setw(3) << (i + 1) << ". " 
                 << setw(15) << sorted[i].first 
                 << " : " << sorted[i].second << "\n";
        }
    }
    cout << "------------------------------------------\n";

    return 0;
}
