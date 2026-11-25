#include "semantic.h"
#include <sstream>
#include <stdexcept>
using namespace std;

bool FuncTable::insert(string name, FuncEntry entry) {
    if (entries.count(name)) return false;
    entries[name] = entry;
    return true;
}

FuncEntry* FuncTable::lookup(string name) {
    if (!entries.count(name)) return nullptr;
    return &entries[name];
}

bool VarTable::insert(string name, VarEntry entry) {
    if (entries.count(name)) return false;
    entries[name] = entry;
    return true;
}

VarEntry* VarTable::lookup(string name) {
    if (!entries.count(name)) return nullptr;
    return &entries[name];
}

vector<string> astLines;
int astPos = 0;

int depthOf(const string& line) {
    int spaces = 0;
    while (spaces < (int)line.size() && line[spaces] == ' ') spaces++;
    return spaces / 2;
}

Node readNode(int depth) {
    istringstream ls(astLines[astPos++]);
    Node n;
    ls >> n.kind >> n.attr;
    while (astPos < (int)astLines.size() && depthOf(astLines[astPos]) == depth + 1)
        n.kids.push_back(readNode(depth + 1));
    return n;
}

Node readAst(istream& in) {
    string line;
    getline(in, line);
    if (line != "AST 1") throw runtime_error("not an ast file");

    astLines.clear();
    astPos = 0;
    while (getline(in, line))
        if (!line.empty()) astLines.push_back(line);

    if (astLines.empty() || depthOf(astLines[0]) != 0) throw runtime_error("bad ast file");
    Node program = readNode(0);
    if (program.kind != "Program" || astPos != (int)astLines.size()) throw runtime_error("bad ast file");
    return program;
}

FuncTable funcs;
VarTable vars;
string currentFunc;

string nameOf(const Node& n) {
    return n.attr.substr(n.attr.find('=') + 1);
}

string errMsg(string msg) {
    return "in function '" + currentFunc + "': " + msg;
}

void check(const Node& n) {
    if (n.kind == "Assign") {
        check(n.kids[0]);
        string name = nameOf(n);
        if (!vars.lookup(name)) vars.insert(name, {name, "local", (int)vars.entries.size()});
        return;
    }
    if (n.kind == "Var" && !vars.lookup(nameOf(n)))
        throw runtime_error(errMsg("variable '" + nameOf(n) + "' is used before it is given a value"));
    if (n.kind == "Call") {
        FuncEntry* f = funcs.lookup(nameOf(n));
        if (!f) throw runtime_error(errMsg("call to undefined function '" + nameOf(n) + "'"));
        if ((int)n.kids.size() != f->paramCount)
            throw runtime_error(errMsg("function '" + f->name + "' expects " + to_string(f->paramCount) +
                                       " argument(s), but got " + to_string(n.kids.size())));
    }
    for (const Node& k : n.kids) check(k);
}

void analyze(const Node& program, ostream& out) {
    funcs = FuncTable();

    for (const Node& f : program.kids) {
        FuncEntry e;
        e.name = nameOf(f);
        for (const Node& p : f.kids[0].kids) e.paramNames.push_back(nameOf(p));
        e.paramCount = e.paramNames.size();
        if (!funcs.insert(e.name, e)) throw runtime_error("function '" + e.name + "' is defined more than once");
    }
    if (!funcs.lookup("main")) throw runtime_error("program has no 'main' function");

    out << "SYMBOLS 1\n";
    for (const Node& f : program.kids) {
        FuncEntry* e = funcs.lookup(nameOf(f));
        currentFunc = e->name;
        vars = VarTable();
        for (const string& p : e->paramNames)
            if (!vars.insert(p, {p, "param", (int)vars.entries.size()}))
                throw runtime_error(errMsg("parameter '" + p + "' is declared more than once"));

        check(f.kids[1]);

        out << "FUNC " << e->name << ' ' << e->paramCount;
        for (const string& p : e->paramNames) out << ' ' << p;
        out << '\n';

        vector<VarEntry> bySlot(vars.entries.size());
        for (const auto& item : vars.entries) bySlot[item.second.slot] = item.second;
        for (const VarEntry& v : bySlot) out << "VAR " << v.name << ' ' << v.kind << ' ' << v.slot << '\n';
    }
}
