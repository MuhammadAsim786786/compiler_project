#pragma once
#include <ostream>
#include <string>
#include <vector>
using namespace std;

struct Token {
    string type;
    string lexeme;
    int line, col;
};

vector<Token> lex(const string& src);
void writeTokens(const vector<Token>& toks, ostream& os);
