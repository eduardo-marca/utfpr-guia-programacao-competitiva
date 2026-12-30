#include <bits/stdc++.h>
using namespace std;

// Conta os pares i < j com v[i] > v[j] (inversões) e ordena v[l..r).
// aux é um vetor auxiliar do mesmo tamanho de v.
long long inversoes(vector<long long>& v, vector<long long>& aux,
                    int l, int r) {
    if (r - l <= 1) return 0;
    int m = (l + r) / 2;
    long long total = inversoes(v, aux, l, m) + inversoes(v, aux, m, r);

    int i = l, j = m, k = l;
    while (i < m || j < r) {
        // Em caso de empate, sai o da esquerda: igualdade não conta.
        if (j == r || (i < m && v[i] <= v[j])) {
            aux[k++] = v[i++];
        } else {
            total += m - i;  // todos os que restam à esquerda são > v[j]
            aux[k++] = v[j++];
        }
    }
    copy(aux.begin() + l, aux.begin() + r, v.begin() + l);
    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long k;
    cin >> n >> k;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;

    vector<long long> s(n + 1), aux(n + 1);

    // Quantos intervalos têm média estritamente menor que t?
    auto menores = [&](long long t) {
        s[0] = 0;
        for (int i = 0; i < n; i++) s[i + 1] = s[i] + a[i] - t;
        return inversoes(s, aux, 0, n + 1);
    };

    // Maior inteiro t com X >= t, ou seja, com menores(t) < k.
    // Invariante: menores(lo) < k e menores(hi) >= k.
    long long lo = 1, hi = 1000000001;
    while (hi - lo > 1) {
        long long t = (lo + hi) / 2;
        if (menores(t) < k) lo = t;
        else hi = t;
    }
    cout << lo << '\n';
}
