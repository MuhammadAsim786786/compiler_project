#include <fstream>
#include <iostream>
#include <map>
#include "ir.h"
using namespace std;

map<string, string> known;

void useKnown(string& operand) {
    if (known.count(operand)) operand = known[operand];
}

void removeEmptyLines(vector<Line>& code) {
    vector<Line> kept;
    for (const Line& w : code)
        if (!w.empty()) kept.push_back(w);
    code = kept;
}

void optimizer1(vector<Line>& code) {
    known.clear();
    for (Line& w : code) {
        string k = kindOf(w);

        if (k == "label" || k == "func") {
            known.clear();
        } else if (k == "assign") {
            if (w.size() == 5 && w[3] == "+") {
                useKnown(w[2]);
                useKnown(w[4]);
                if (isNumber(w[2]) && isNumber(w[4])) w = {w[0], "=", to_string(stoll(w[2]) + stoll(w[4]))};
            } else if (w[2] == "call") {
                for (int i = 4; i < (int)w.size(); i++) useKnown(w[i]);
            } else {
                useKnown(w[2]);
            }

            if (w.size() == 3 && isNumber(w[2]))
                known[w[0]] = w[2];
            else
                known.erase(w[0]);
        } else if (k == "ifnot") {
            useKnown(w[1]);
            useKnown(w[3]);
            if (isNumber(w[1]) && isNumber(w[3])) {
                if (stoll(w[1]) < stoll(w[3]))
                    w.clear();
                else
                    w = {"goto", w[5]};
            }
        } else if (k == "return") {
            useKnown(w[1]);
        }
    }
    removeEmptyLines(code);
}

void optimizer2(vector<Line>& code) {
    bool unreachable = false;
    for (Line& w : code) {
        string k = kindOf(w);
        if (k == "label" || k == "func" || k == "endfunc")
            unreachable = false;
        else if (unreachable)
            w.clear();
        else if (k == "return" || k == "goto")
            unreachable = true;
    }
    removeEmptyLines(code);

    for (int i = 0; i + 1 < (int)code.size(); i++)
        if (kindOf(code[i]) == "goto" && code[i + 1][0] == code[i][1] + ":") code[i].clear();
    removeEmptyLines(code);

    map<string, int> uses;
    for (const Line& w : code) {
        string k = kindOf(w);
        if (k == "goto") uses[w[1] + ":"]++;
        if (k == "ifnot") uses[w[5] + ":"]++;
        if (k == "ifnot" || k == "return") uses[w[1]]++;
        if (k == "ifnot") uses[w[3]]++;
        if (k == "assign")
            for (int i = 2; i < (int)w.size(); i++) uses[w[i]]++;
    }

    for (int i = 0; i < (int)code.size(); i++) {
        Line& w = code[i];
        if (w.empty()) continue;
        string k = kindOf(w);
        if (k == "label" && uses[w[0]] == 0) {
            w.clear();
        } else if (k == "assign" && w[0][0] == '_') {
            bool isCall = w[2] == "call";
            if (uses[w[0]] == 0 && !isCall) {
                w.clear();
            } else if (uses[w[0]] == 1 && i + 1 < (int)code.size() && code[i + 1].size() == 3 &&
                       code[i + 1][1] == "=" && code[i + 1][2] == w[0]) {
                w[0] = code[i + 1][0];
                code[i + 1].clear();
            }
        }
    }
    removeEmptyLines(code);
}

int main(int argc, char** argv) {
    string mode = argc == 3 ? argv[1] : "";
    if (argc < 2 || argc > 3 || (argc == 3 && mode != "-1" && mode != "-2")) {
        cerr << "usage: optimizer [-1|-2] <file.ir>\n";
        return 1;
    }
    string irPath = argv[argc - 1];
    ifstream in(irPath);
    if (!in) {
        cerr << "cannot open " << irPath << "\n";
        return 1;
    }

    try {
        vector<Line> code = readIr(in);
        vector<Line> before;
        do {
            before = code;
            if (mode != "-2") optimizer1(code);
            if (mode != "-1") optimizer2(code);
        } while (code != before);

        string outPath = baseName(irPath) + ".opt.ir";
        ofstream out(outPath);
        writeIr(code, out);
        cout << "wrote " << outPath << "\n";
    } catch (const exception& e) {
        cerr << baseName(irPath) << ".txt: " << e.what() << "\n";
        return 1;
    }
}
