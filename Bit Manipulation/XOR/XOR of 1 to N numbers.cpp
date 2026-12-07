#include <iostream>
using namespace std;

int XOR1toN(int n) {
    if (n % 4 == 0) return n;
    if (n % 4 == 1) return 1;
    if (n % 4 == 2) return n + 1;
    return 0;
}

int findXOR(int l, int r) {
    return XOR1toN(r) ^ XOR1toN(l - 1);
}

int main() {
    int l = 4, r = 8;
    
    cout << findXOR(l, r);

    return 0;
}

/*

Notes:
XOR (1 to n) = repeating pattern of 4:

    n % 4 == 0      Result = n;
    n % 4 == 1      Result = 1;
    n % 4 == 2      Result = n + 1;
	n % 4 == 3      Result = 0;

*/