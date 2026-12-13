#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include "codegen.h"
using namespace std;

int main(int argc, char** argv) {
    bool oneToOne = argc == 3 && string(argv[1]) == "-1";
    if (argc != 2 && !oneToOne) {
        cerr << "usage: codegen [-1] <file.ast>\n";
        return 1;
    }
    string astPath = argv[argc - 1];
    filesystem::path base(astPath);
    string symbolsPath = filesystem::path(base).replace_extension(".symbols").string();
    string source = filesystem::path(base).replace_extension(".txt").string();

    ifstream astIn(astPath);
    ifstream symbolsIn(symbolsPath);
    if (!astIn) {
        cerr << "cannot open " << astPath << "\n";
        return 1;
    }
    if (!symbolsIn) {
        cerr << "cannot open " << symbolsPath << " (run the semantic analyzer first)\n";
        return 1;
    }

    try {
        Node program = readAst(astIn);
        ostringstream code;
        generate(program, symbolsIn, code, !oneToOne);
        string outPath = filesystem::path(base).replace_extension(".ir").string();
        ofstream out(outPath);
        out << code.str();
        cout << "wrote " << outPath << "\n";
    } catch (const exception& e) {
        cerr << source << ": " << e.what() << "\n";
        return 1;
    }
}
