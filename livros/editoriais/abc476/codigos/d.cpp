#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    long long k, x, y;
    cin >> n >> m >> k >> x >> y;
    vector<long long> a(n), b(m);
    for (auto& v : a) cin >> v;
    for (auto& v : b) cin >> v;
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());

    // Começa com todas as sobremesas; "sobrem" delas cabem no dinheiro.
    int sobrem = n;
    long long soma = accumulate(a.begin(), a.end(), 0LL);

    long long dinheiro = x + k * y;  // total em dólares, menos as bebidas
    long long notas = y;             // notas de K ainda não usadas
    int melhor = 0;
    for (int j = 0; j <= m; j++) {  // j bebidas mais baratas
        if (j > 0) {
            notas -= (b[j - 1] + k - 1) / k;  // teto de b / k
            dinheiro -= b[j - 1];
            if (notas < 0) break;  // nem com mais bebidas daria
        }
        // O dinheiro só diminui, então as sobremesas também.
        while (soma > dinheiro) soma -= a[--sobrem];
        melhor = max(melhor, j + sobrem);
    }
    cout << melhor << '\n';
}
