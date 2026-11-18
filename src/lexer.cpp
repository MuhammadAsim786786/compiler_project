#include "lexer.h"
#include <cctype>
#include <map>
#include <stdexcept>
using namespace std;

map<string, string> keywords = {
    {"int", "INT"},     {"medalo", "MEDALO"}, {"jabtak", "JABTAK"}, {"agar", "AGAR"},
    {"warna", "WARNA"}, {"wapas", "WAPAS"},   {"shuru", "SHURU"},   {"khatam", "KHATAM"}};

map<char, string> symbols = {
    {'(', "LPAREN"}, {')', "RPAREN"}, {';', "SEMI"}, {',', "COMMA"}, {'+', "PLUS"}, {'<', "LT"}};

vector<Token> lex(const string& s) {
    vector<Token> out;
    int line = 1;
    int lineStart = 0;
    int i = 0;

    while (i < (int)s.size()) {
        unsigned char c = s[i];
        int col = i - lineStart + 1;

        if (c == '\n') {
            line++;
            i++;
            lineStart = i;
        } else if (isspace(c)) {
            i++;
        } else if (isalpha(c)) {
            int start = i;
            while (i < (int)s.size() && (isalnum((unsigned char)s[i]) || s[i] == '_')) i++;
            string word = s.substr(start, i - start);
            string type = keywords.count(word) ? keywords[word] : "ID";
            out.push_back({type, word, line, col});
        } else if (isdigit(c)) {
            int start = i;
            while (i < (int)s.size() && isdigit((unsigned char)s[i])) i++;
            if (i < (int)s.size() && (isalpha((unsigned char)s[i]) || s[i] == '_')) {
                while (i < (int)s.size() && (isalnum((unsigned char)s[i]) || s[i] == '_')) i++;
                throw runtime_error(to_string(line) + ":" + to_string(col) + ": invalid number '" +
                                    s.substr(start, i - start) + "'");
            }
            out.push_back({"NUM", s.substr(start, i - start), line, col});
        } else if (symbols.count(c)) {
            out.push_back({symbols[c], string(1, c), line, col});
            i++;
        } else {
            int len = 1;
            while (i + len < (int)s.size() && (s[i + len] & 0xC0) == 0x80) len++;
            throw runtime_error(to_string(line) + ":" + to_string(col) + ": unexpected character '" +
                                s.substr(i, len) + "'");
        }
    }

    out.push_back({"EOF", "", line, i - lineStart + 1});
    return out;
}

void writeTokens(const vector<Token>& toks, ostream& os) {
    os << "TOKENS 1\n";
    for (const Token& t : toks) {
        os << t.line << ' ' << t.col << ' ' << t.type;
        if (t.type != "EOF") os << ' ' << t.lexeme;
        os << '\n';
    }
}
