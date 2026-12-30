#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<long long> b(n);
        // b[i] é a[i] com o sinal trocado nas posições ímpares (de 1 a n).
        // Em b, a operação é uma troca simples de vizinhos.
        for (int i = 0; i < n; i++) {
            cin >> b[i];
            if (i % 2 == 0) b[i] = -b[i];  // i = 0 é a posição 1
        }
        sort(b.begin(), b.end());

        // As ceil(n/2) posições ímpares entram com sinal de menos na soma:
        // recebem os menores valores. As pares recebem os maiores.
        int impares = (n + 1) / 2;
        long long soma = 0;
        for (int i = 0; i < n; i++) soma += i < impares ? -b[i] : b[i];
        cout << soma << '\n';
    }
}
