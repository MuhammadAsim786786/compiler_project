#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include "semantic.h"
using namespace std;

int main(int argc, char** argv) {
    if (argc != 2) {
        cerr << "usage: semantic <file.ast>\n";
        return 1;
    }
    ifstream in(argv[1]);
    if (!in) {
        cerr << "cannot open " << argv[1] << "\n";
        return 1;
    }

    filesystem::path base(argv[1]);
    string source = base.replace_extension(".txt").string();

    try {
        Node program = readAst(in);
        ostringstream symbols;
        analyze(program, symbols);
        filesystem::path outPath = base.replace_extension(".symbols");
        ofstream out(outPath);
        out << symbols.str();
        cout << "wrote " << outPath.string() << "\n";
    } catch (const exception& e) {
        cerr << source << ": " << e.what() << "\n";
        return 1;
    }
}
