#include <iostream>
using namespace std;

extern "C" long citu_main();

int main() {
    cout << "main returned " << citu_main() << "\n";
    return 0;
}
