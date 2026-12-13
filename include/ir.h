#pragma once
#include <istream>
#include <ostream>
#include <string>
#include <vector>
using namespace std;

typedef vector<string> Line;

vector<Line> readIr(istream& in);
void writeIr(const vector<Line>& code, ostream& out);
string kindOf(const Line& w);
bool isNumber(const string& s);
string baseName(const string& path);
