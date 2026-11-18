#include <filesystem>
#include <fstream>
#include <iostream>
#include "parser.h"
using namespace std;

int main(int argc, char** argv) {
    if (argc != 2) {
        cerr << "usage: parser <file.tokens>\n";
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
        vector<Token> toks = readTokens(in);
        Node ast = parse(toks);
        filesystem::path outPath = base.replace_extension(".ast");
        ofstream out(outPath);
        out << "AST 1\n";
        printNode(ast, out);
        cout << "wrote " << outPath.string() << "\n";
    } catch (const exception& e) {
        cerr << source << ":" << e.what() << "\n";
        return 1;
    }
}
