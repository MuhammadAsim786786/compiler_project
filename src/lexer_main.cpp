#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include "lexer.h"
using namespace std;
int main(int argc, char** argv) {
    if (argc != 2) {
        cerr << "usage: lexer <file.txt>\n";
        return 1;
    }
    ifstream in(argv[1]);
    if (!in) {
        cerr << "cannot open " << argv[1] << "\n";
        return 1;
    }
    stringstream ss;
    ss << in.rdbuf();

    try {
        vector<Token> toks = lex(ss.str());
        filesystem::path outPath = filesystem::path(argv[1]).replace_extension(".tokens");
        ofstream out(outPath);
        writeTokens(toks, out);
        cout << "wrote " << outPath.string() << "\n";
    } catch (const exception& e) {
        cerr << argv[1] << ":" << e.what() << "\n";
        return 1;
    }
}
