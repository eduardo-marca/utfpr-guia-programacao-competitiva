#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b;
    cin >> a >> b;
    // a / b == 9 em C++ aceitaria 66 / 7, que não é inteiro. Por isso a
    // divisão é testada como a == 9 * b.
    bool nove = a + b == 9 || a - b == 9 || a * b == 9 || a == 9 * b;
    cout << (nove ? "Nine" : "Nein") << '\n';
}
