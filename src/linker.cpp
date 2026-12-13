#include <cstdlib>
#include <filesystem>
#include <iostream>
#include "ir.h"
using namespace std;

int main(int argc, char** argv) {
    if (argc != 2) {
        cerr << "usage: linker <file.s>\n";
        return 1;
    }
    string asmPath = argv[1];
    if (!filesystem::exists(asmPath)) {
        cerr << "cannot open " << asmPath << "\n";
        return 1;
    }
    string exePath = baseName(asmPath);
    string runtime = (filesystem::path(argv[0]).parent_path() / ".." / "lib" / "runtime.cpp").string();

    string command = "c++ \"" + asmPath + "\" \"" + runtime + "\" -o \"" + exePath + "\"";
    if (system(command.c_str()) != 0) {
        cerr << "linking failed\n";
        return 1;
    }
    cout << "wrote " << exePath << "\n";
}
