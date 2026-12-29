#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    // passos[v]: menor quantidade de passos de v até 0
    vector<int> passos(n + 1, INT_MAX);
    passos[0] = 0;
    for (int v = 1; v <= n; v++)
        for (int x = v; x > 0; x /= 10) {
            int digito = x % 10;
            if (digito > 0) passos[v] = min(passos[v], passos[v - digito] + 1);
        }
    cout << passos[n] << '\n';
}
