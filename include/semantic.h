#pragma once
#include <istream>
#include <ostream>
#include <string>
#include <unordered_map>
#include <vector>
#include "parser.h"
using namespace std;

struct FuncEntry {
    string name;
    int paramCount;
    vector<string> paramNames;
};

struct VarEntry {
    string name;
    string kind;
    int slot;
};

struct FuncTable {
    unordered_map<string, FuncEntry> entries;
    bool insert(string name, FuncEntry entry);
    FuncEntry* lookup(string name);
};

struct VarTable {
    unordered_map<string, VarEntry> entries;
    bool insert(string name, VarEntry entry);
    VarEntry* lookup(string name);
};

Node readAst(istream& in);
string nameOf(const Node& n);
void analyze(const Node& program, ostream& out);
