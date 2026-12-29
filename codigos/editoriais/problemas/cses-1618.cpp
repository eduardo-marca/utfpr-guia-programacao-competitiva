#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, zeros = 0;
    cin >> n;
    while (n > 0) {
        n /= 5;      // múltiplos de 5, depois de 25, de 125...
        zeros += n;
    }
    cout << zeros << '\n';
}
