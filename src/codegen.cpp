#include "codegen.h"
#include <cctype>
#include <map>
#include <sstream>
#include <stdexcept>
using namespace std;

map<string, vector<string>> varsOf;
ostringstream ir;
int tempCount = 0;
int labelCount = 0;
bool optimized = true;

void readSymbols(istream& in) {
    string line;
    getline(in, line);
    if (line != "SYMBOLS 1") throw runtime_error("not a symbols file");

    varsOf.clear();
    string current;
    while (getline(in, line)) {
        istringstream ls(line);
        string word, name, kind;
        int slot;
        ls >> word >> name;
        if (word == "FUNC") {
            current = name;
            varsOf[current] = {};
        } else if (word == "VAR" && (ls >> kind >> slot) && slot == (int)varsOf[current].size()) {
            varsOf[current].push_back(name);
        } else {
            throw runtime_error("bad symbols line '" + line + "'");
        }
    }
}

string newTemp() {
    return "_t" + to_string(tempCount++);
}

string newLabel() {
    return "L" + to_string(labelCount++);
}

bool isNum(const string& s) {
    return isdigit((unsigned char)s[0]);
}

string resultName(string target) {
    if (optimized && target != "") return target;
    return newTemp();
}

string genExpr(const Node& n, string target = "") {
    if (n.kind == "Num" || n.kind == "Var") return nameOf(n);

    if (n.kind == "Add") {
        string left = genExpr(n.kids[0]);
        string right = genExpr(n.kids[1]);
        if (optimized && isNum(left) && isNum(right)) return to_string(stoll(left) + stoll(right));
        string t = resultName(target);
        ir << "  " << t << " = " << left << " + " << right << "\n";
        return t;
    }

    if (n.kind == "Call") {
        string args;
        for (const Node& k : n.kids) args += " " + genExpr(k);
        string t = resultName(target);
        ir << "  " << t << " = call " << nameOf(n) << args << "\n";
        return t;
    }

    throw runtime_error("unknown expression '" + n.kind + "'");
}

void genJumpIfFalse(const Node& less, string label) {
    string left = genExpr(less.kids[0]);
    string right = genExpr(less.kids[1]);
    ir << "  ifnot " << left << " < " << right << " goto " << label << "\n";
}

void genBlock(const Node& block);

void genStmt(const Node& s) {
    if (s.kind == "Assign") {
        string value = genExpr(s.kids[0], nameOf(s));
        if (!optimized || value != nameOf(s)) ir << "  " << nameOf(s) << " = " << value << "\n";
    } else if (s.kind == "Return") {
        string value = genExpr(s.kids[0]);
        ir << "  return " << value << "\n";
    } else if (s.kind == "While") {
        string start = newLabel();
        string end = newLabel();
        ir << start << ":\n";
        genJumpIfFalse(s.kids[0], end);
        genBlock(s.kids[1]);
        ir << "  goto " << start << "\n";
        ir << end << ":\n";
    } else if (s.kind == "If" && s.kids.size() == 2) {
        string end = newLabel();
        genJumpIfFalse(s.kids[0], end);
        genBlock(s.kids[1]);
        ir << end << ":\n";
    } else if (s.kind == "If") {
        string elseLabel = newLabel();
        string end = newLabel();
        genJumpIfFalse(s.kids[0], elseLabel);
        genBlock(s.kids[1]);
        ir << "  goto " << end << "\n";
        ir << elseLabel << ":\n";
        genBlock(s.kids[2]);
        ir << end << ":\n";
    } else {
        throw runtime_error("unknown statement '" + s.kind + "'");
    }
}

void genBlock(const Node& block) {
    for (const Node& s : block.kids) genStmt(s);
}

void genFunc(const Node& f) {
    string name = nameOf(f);
    if (!varsOf.count(name)) throw runtime_error("function '" + name + "' is missing from the symbols file");

    tempCount = 0;
    ir << "func " << name;
    for (const Node& p : f.kids[0].kids) ir << ' ' << nameOf(p);
    ir << "\nvars";
    for (const string& v : varsOf[name]) ir << ' ' << v;
    ir << "\n";

    const Node& body = f.kids[1];
    genBlock(body);
    bool endsWithReturn = !body.kids.empty() && body.kids.back().kind == "Return";
    if (!optimized || !endsWithReturn) ir << "  return 0\n";
    ir << "endfunc\n";
}

void generate(const Node& program, istream& symbols, ostream& out, bool slightlyOptimized) {
    optimized = slightlyOptimized;
    readSymbols(symbols);
    ir.str("");
    labelCount = 0;

    for (const Node& f : program.kids) genFunc(f);
    out << "IR 1\n" << ir.str();
}
