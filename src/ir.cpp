#include "ir.h"
#include <cctype>
#include <sstream>
#include <stdexcept>
using namespace std;

vector<Line> readIr(istream& in) {
    string line;
    getline(in, line);
    if (line != "IR 1") throw runtime_error("not an ir file");

    vector<Line> code;
    while (getline(in, line)) {
        istringstream ls(line);
        Line w;
        string word;
        while (ls >> word) w.push_back(word);
        if (!w.empty()) code.push_back(w);
    }
    return code;
}

void writeIr(const vector<Line>& code, ostream& out) {
    out << "IR 1\n";
    for (const Line& w : code) {
        string k = kindOf(w);
        if (k != "func" && k != "vars" && k != "endfunc" && k != "label") out << "  ";
        for (int i = 0; i < (int)w.size(); i++) out << (i > 0 ? " " : "") << w[i];
        out << "\n";
    }
}

string kindOf(const Line& w) {
    if (w.size() >= 3 && w[1] == "=") return "assign";
    if (w.size() == 1 && w[0].back() == ':') return "label";
    return w[0];
}

bool isNumber(const string& s) {
    return !s.empty() && isdigit((unsigned char)s[0]);
}

string baseName(const string& path) {
    string base = path.substr(0, path.rfind('.'));
    if (base.size() > 4 && base.substr(base.size() - 4) == ".opt") base = base.substr(0, base.size() - 4);
    return base;
}
