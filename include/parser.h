#pragma once
#include <istream>
#include <ostream>
#include "lexer.h"
using namespace std;

struct Node {
    string kind;
    string attr;
    vector<Node> kids;
};

vector<Token> readTokens(istream& in);
Node parse(const vector<Token>& toks);
void printNode(const Node& n, ostream& os, int depth = 0);
