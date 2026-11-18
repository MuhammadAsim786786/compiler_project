#include "parser.h"
#include <sstream>
#include <stdexcept>
using namespace std;

vector<Token> readTokens(istream& in) {
    string line;
    getline(in, line);
    if (line != "TOKENS 1") throw runtime_error("0:0: not a tokens file");

    vector<Token> toks;
    while (getline(in, line)) {
        istringstream ls(line);
        Token t;
        if (!(ls >> t.line >> t.col >> t.type))
            throw runtime_error("0:0: bad token line '" + line + "'");
        if (t.type == "EOF") {
            toks.push_back(t);
            return toks;
        }
        if (!(ls >> t.lexeme))
            throw runtime_error("0:0: bad token line '" + line + "'");
        toks.push_back(t);
    }
    throw runtime_error("0:0: tokens file has no EOF line");
}

void printNode(const Node& n, ostream& os, int depth) {
    os << string(depth * 2, ' ') << n.kind;
    if (!n.attr.empty()) os << ' ' << n.attr;
    os << '\n';
    for (const Node& k : n.kids) printNode(k, os, depth + 1);
}

vector<Token> tokens;
int pos = 0;

Node mk(string kind, string attr = "") {
    Node n;
    n.kind = kind;
    n.attr = attr;
    return n;
}

bool is(string type) {
    return tokens[pos].type == type;
}

bool accept(string type) {
    if (!is(type)) return false;
    pos++;
    return true;
}

string errMsg(string msg) {
    Token k = tokens[pos];
    string found = k.type == "EOF" ? "end of file" : "'" + k.lexeme + "'";
    return to_string(k.line) + ":" + to_string(k.col) + ": " + msg + ", found " + found;
}

Token eat(string type) {
    if (!is(type)) throw runtime_error(errMsg("expected " + type));
    return tokens[pos++];
}

Node expr();
Node block();

Node term() {
    if (is("NUM")) return mk("Num", "value=" + tokens[pos++].lexeme);
    if (accept("LPAREN")) {
        Node e = expr();
        eat("RPAREN");
        return e;
    }
    if (is("ID")) {
        string name = tokens[pos++].lexeme;
        if (!accept("LPAREN")) return mk("Var", "name=" + name);
        Node call = mk("Call", "name=" + name);
        if (!is("RPAREN")) {
            do {
                call.kids.push_back(expr());
            } while (accept("COMMA"));
        }
        eat("RPAREN");
        return call;
    }
    throw runtime_error(errMsg("expected an expression"));
}

Node expr() {
    Node left = term();
    while (accept("PLUS")) {
        Node add = mk("Add");
        add.kids.push_back(left);
        add.kids.push_back(term());
        left = add;
    }
    return left;
}

Node cond() {
    eat("LPAREN");
    Node c = mk("Less");
    c.kids.push_back(expr());
    eat("LT");
    c.kids.push_back(expr());
    eat("RPAREN");
    return c;
}

Node stmt() {
    if (is("ID")) {
        Node s = mk("Assign", "name=" + tokens[pos++].lexeme);
        eat("MEDALO");
        s.kids.push_back(expr());
        eat("SEMI");
        return s;
    }
    if (accept("JABTAK")) {
        Node s = mk("While");
        s.kids.push_back(cond());
        s.kids.push_back(block());
        return s;
    }
    if (accept("AGAR")) {
        Node s = mk("If");
        s.kids.push_back(cond());
        s.kids.push_back(block());
        if (accept("WARNA")) s.kids.push_back(block());
        return s;
    }
    if (accept("WAPAS")) {
        Node s = mk("Return");
        s.kids.push_back(expr());
        eat("SEMI");
        return s;
    }
    throw runtime_error(errMsg("expected a statement"));
}

Node block() {
    Node b = mk("Block");
    eat("SHURU");
    while (!is("KHATAM")) b.kids.push_back(stmt());
    eat("KHATAM");
    return b;
}

Node func() {
    eat("INT");
    Node f = mk("Func", "name=" + eat("ID").lexeme);
    eat("LPAREN");
    Node params = mk("Params");
    if (is("INT")) {
        do {
            eat("INT");
            params.kids.push_back(mk("Param", "name=" + eat("ID").lexeme));
        } while (accept("COMMA"));
    }
    eat("RPAREN");
    f.kids.push_back(params);
    f.kids.push_back(block());
    return f;
}

Node parse(const vector<Token>& toks) {
    tokens = toks;
    pos = 0;
    Node program = mk("Program");
    while (!is("EOF")) program.kids.push_back(func());
    return program;
}
