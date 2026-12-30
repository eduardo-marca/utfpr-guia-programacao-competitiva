#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        // Múltiplo de 3: o resto da divisão por 3 é zero.
        if (i % 3 == 0) cout << "Fizz\n";
        else cout << i << '\n';
    }
}
