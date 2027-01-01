#include <bits/stdc++.h>
using namespace std;

int main() {
    long long x;
    cin >> x;
    long long q = x / 10;     // o C++ corta a parte decimal
    if (x % 10 < 0) q--;      // negativo com resto: desce mais um
    cout << q << '\n';
}
