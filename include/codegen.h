#pragma once
#include <istream>
#include <ostream>
#include "semantic.h"
using namespace std;

void generate(const Node& program, istream& symbols, ostream& out, bool slightlyOptimized);
