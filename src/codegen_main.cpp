#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include "codegen.h"
using namespace std;

int main(int argc, char** argv) {
    if (argc != 2) {
        cerr << "usage: codegen <file.ast>\n";
        return 1;
    }
    filesystem::path base(argv[1]);
    string symbolsPath = filesystem::path(base).replace_extension(".symbols").string();
    string source = filesystem::path(base).replace_extension(".txt").string();

    ifstream astIn(argv[1]);
    ifstream symbolsIn(symbolsPath);
    if (!astIn) {
        cerr << "cannot open " << argv[1] << "\n";
        return 1;
    }
    if (!symbolsIn) {
        cerr << "cannot open " << symbolsPath << " (run the semantic analyzer first)\n";
        return 1;
    }

    try {
        Node program = readAst(astIn);
        ostringstream code;
        generate(program, symbolsIn, code);
        string outPath = filesystem::path(base).replace_extension(".ir").string();
        ofstream out(outPath);
        out << code.str();
        cout << "wrote " << outPath << "\n";
    } catch (const exception& e) {
        cerr << source << ": " << e.what() << "\n";
        return 1;
    }
}
