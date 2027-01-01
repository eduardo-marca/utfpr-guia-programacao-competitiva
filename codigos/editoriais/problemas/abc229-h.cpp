#include <bits/stdc++.h>
using namespace std;

const long long UM = 1LL << 40;  // o valor 1; as frações são exatas
const long long INF = 1LL << 50;

// Número mais simples estritamente entre l e r (com l < r).
long long simples(long long l, long long r) {
    if (l < 0 && r > 0) return 0;
    if (r <= 0) return -simples(-r, -l);
    for (long long passo = UM;; passo /= 2) {
        long long x = (l / passo + 1) * passo;  // próximo múltiplo
        if (x < r) return x;
    }
}

map<string, long long> memo;

// Vantagem de Takahashi em uma coluna, lida de cima para baixo.
long long valor(const string& c) {
    auto it = memo.find(c);
    if (it != memo.end()) return it->second;
    long long l = -INF, r = INF;  // melhores jogadas de cada um
    for (size_t i = 0; i < c.size(); i++) {
        if (c[i] == '.') continue;
        string come = c;
        come[i] = '.';
        long long v = valor(come);
        if (c[i] == 'B') l = max(l, v);  // Takahashi come a preta
        else r = min(r, v);              // Snuke come a branca
        if (i > 0 && c[i - 1] == '.') {
            string sobe = c;
            swap(sobe[i], sobe[i - 1]);
            v = valor(sobe);
            if (c[i] == 'W') l = max(l, v);
            else r = min(r, v);
        }
    }
    return memo[c] = simples(l, r);
}

int main() {
    int n;
    cin >> n;
    vector<string> g(n);
    for (string& s : g) cin >> s;
    long long total = 0;
    for (int j = 0; j < n; j++) {
        string coluna;
        for (int i = 0; i < n; i++) coluna += g[i][j];
        total += valor(coluna);
    }
    cout << (total > 0 ? "Takahashi" : "Snuke") << '\n';
}
