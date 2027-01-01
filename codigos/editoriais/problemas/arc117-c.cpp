#include <bits/stdc++.h>
using namespace std;

// C(n, k) módulo 3, pelo teorema de Lucas.
int binomial(int n, int k) {
    const int C[3][3] = {{1, 0, 0}, {1, 1, 0}, {1, 2, 1}};
    int r = 1;
    while (n > 0) {
        r = r * C[n % 3][k % 3] % 3;
        n /= 3;
        k /= 3;
    }
    return r;
}

int main() {
    int n;
    string s;
    cin >> n >> s;
    const string cores = "BWR";  // B = 0, W = 1, R = 2
    int soma = 0;
    for (int i = 0; i < n; i++) {
        soma += binomial(n - 1, i) * (int)cores.find(s[i]);
        soma %= 3;
    }
    // Cada andar troca o sinal; são n - 1 andares acima da base.
    if (n % 2 == 0) soma = (3 - soma) % 3;
    cout << cores[soma] << '\n';
}
