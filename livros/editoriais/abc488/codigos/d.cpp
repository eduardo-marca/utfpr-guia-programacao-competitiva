#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> salto(n);  // salto[i]: sala de i depois de 2^j operações
    for (int& p : salto) {
        cin >> p;
        p--;  // salas de 0 a n-1
    }

    // Compõe a função com ela mesma: 1, 2, 4, ... operações.
    // Para quando o número de operações chega a pelo menos n.
    for (int ops = 1; ops < n; ops *= 2) {
        vector<int> dobro(n);
        for (int i = 0; i < n; i++) dobro[i] = salto[salto[i]];
        salto = dobro;
    }

    // Quem está na mesma sala agora forma um grupo.
    vector<long long> pessoas(n, 0);
    for (int i = 0; i < n; i++) pessoas[salto[i]]++;

    long long pares = 0;
    for (long long c : pessoas) pares += c * (c - 1) / 2;
    cout << pares << '\n';
}
