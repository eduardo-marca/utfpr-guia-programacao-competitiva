#include <bits/stdc++.h>
using namespace std;

// peso[q] pessoas moram no ponto q de uma reta. Devolve, para cada ponto c,
// a soma das distâncias de todas elas até c.
vector<long long> somas(const vector<long long>& peso) {
    int n = peso.size();
    long long total = 0;
    vector<long long> soma(n, 0);
    for (int q = 0; q < n; q++) {
        total += peso[q];
        soma[0] += peso[q] * q;
    }
    long long antes = 0;  // pessoas nos pontos 0..c
    for (int c = 0; c + 1 < n; c++) {
        antes += peso[c];
        // De c para c + 1: quem ficou para trás anda 1 a mais; os outros,
        // 1 a menos.
        soma[c + 1] = soma[c] + antes - (total - antes);
    }
    return soma;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long m;
    cin >> n >> m;
    vector<long long> a(n), b(n);
    for (auto& v : a) cin >> v;
    for (auto& v : b) cin >> v;

    // Diagonais: u = i + j e v = i - j, com n - 1 somado para não ficar
    // negativo. Os índices i e j começam em 0.
    vector<long long> peso_u(2 * n - 1, 0), peso_v(2 * n - 1, 0);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            long long pessoas = a[i] * b[j] % m;
            peso_u[i + j] += pessoas;
            peso_v[i - j + n - 1] += pessoas;
        }
    vector<long long> soma_u = somas(peso_u), soma_v = somas(peso_v);

    long long resposta = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            // max(|di|, |dj|) = (|du| + |dv|) / 2
            long long f = (soma_u[i + j] + soma_v[i - j + n - 1]) / 2;
            resposta ^= f + (long long)i * n + j;
        }
    cout << resposta << '\n';
}
