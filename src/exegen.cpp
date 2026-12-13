#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include "ir.h"
using namespace std;

map<string, int> slotOf;
ostringstream as;

string addr(const string& name) {
    if (!slotOf.count(name)) throw runtime_error("unknown variable '" + name + "'");
    return "[rbp - " + to_string(8 * (slotOf[name] + 1)) + "]";
}

void load(const string& reg, const string& operand) {
    if (isNumber(operand))
        as << "  movabs " << reg << ", " << operand << "\n";
    else
        as << "  mov " << reg << ", " << addr(operand) << "\n";
}

void store(const string& name) {
    as << "  mov " << addr(name) << ", rax\n";
}

void genFunction(const vector<Line>& code, int start, int end) {
    const Line& header = code[start];
    const Line& vars = code[start + 1];
    string name = header[1];
    int paramCount = header.size() - 2;
    if (name == "main" && paramCount > 0) throw runtime_error("main must not have parameters");

    slotOf.clear();
    for (int i = 1; i < (int)vars.size(); i++) slotOf[vars[i]] = i - 1;
    for (int i = start; i < end; i++)
        if (kindOf(code[i]) == "assign" && !slotOf.count(code[i][0])) {
            int next = slotOf.size();
            slotOf[code[i][0]] = next;
        }
    int frameSize = (slotOf.size() * 8 + 15) / 16 * 16;

    as << "\n.globl _citu_" << name << "\n";
    as << "_citu_" << name << ":\n";
    as << "  push rbp\n";
    as << "  mov rbp, rsp\n";
    as << "  sub rsp, " << frameSize << "\n";
    for (int p = 0; p < paramCount; p++) {
        as << "  mov rax, [rbp + " << 16 + 8 * p << "]\n";
        store(header[2 + p]);
    }

    for (int i = start + 2; i < end; i++) {
        const Line& w = code[i];
        string k = kindOf(w);

        if (k == "label") {
            as << w[0] << "\n";
        } else if (k == "goto") {
            as << "  jmp " << w[1] << "\n";
        } else if (k == "ifnot") {
            load("rax", w[1]);
            load("rcx", w[3]);
            as << "  cmp rax, rcx\n";
            as << "  jge " << w[5] << "\n";
        } else if (k == "return") {
            load("rax", w[1]);
            as << "  mov rsp, rbp\n";
            as << "  pop rbp\n";
            as << "  ret\n";
        } else if (k == "assign" && w.size() == 3) {
            load("rax", w[2]);
            store(w[0]);
        } else if (k == "assign" && w[2] == "call") {
            int argCount = w.size() - 4;
            if (argCount % 2 == 1) as << "  sub rsp, 8\n";
            for (int a = w.size() - 1; a >= 4; a--) {
                load("rax", w[a]);
                as << "  push rax\n";
            }
            as << "  call _citu_" << w[3] << "\n";
            as << "  add rsp, " << (argCount + argCount % 2) * 8 << "\n";
            store(w[0]);
        } else if (k == "assign" && w.size() == 5 && w[3] == "+") {
            load("rax", w[2]);
            load("rcx", w[4]);
            as << "  add rax, rcx\n";
            store(w[0]);
        } else {
            throw runtime_error("unknown ir instruction '" + w[0] + "'");
        }
    }
}

int main(int argc, char** argv) {
    if (argc != 2) {
        cerr << "usage: exegen <file.opt.ir>\n";
        return 1;
    }
    ifstream in(argv[1]);
    if (!in) {
        cerr << "cannot open " << argv[1] << "\n";
        return 1;
    }
    string base = baseName(argv[1]);

    try {
        vector<Line> code = readIr(in);
        as << ".intel_syntax noprefix\n";
        as << ".text\n";
        for (int i = 0; i < (int)code.size(); i++) {
            if (kindOf(code[i]) != "func") continue;
            int end = i;
            while (end < (int)code.size() && kindOf(code[end]) != "endfunc") end++;
            genFunction(code, i, end);
            i = end;
        }

        string outPath = base + ".s";
        ofstream out(outPath);
        out << as.str();
        cout << "wrote " << outPath << "\n";
    } catch (const exception& e) {
        cerr << base << ".txt: " << e.what() << "\n";
        return 1;
    }
}
