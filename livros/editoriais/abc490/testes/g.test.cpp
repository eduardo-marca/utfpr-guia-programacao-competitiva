// Problema G: contra duas forças brutas. A primeira tenta todos os destinos
// Y de cada pessoa, com N <= 4. A segunda é uma DP sobre (conjunto de
// cores, posição), com até 8 cores e coordenadas pequenas.
#include "scripts/teste_solucao.hpp"
#include "../codigos/g.cpp"
#undef main

using Pessoas = vector<pair<int, int>>;  // (coordenada, cor de 0 a 7)

ll todos_os_destinos(const Pessoas& p, int teto) {
    int n = p.size();
    vector<int> y(n);
    ll melhor = LLONG_MAX;
    function<void(int, ll)> tenta = [&](int i, ll custo) {
        if (i == n) {
            for (int c = 0; c < 8; c++) {
                int lo = INT_MAX, hi = INT_MIN, q = 0;
                for (int j = 0; j < n; j++)
                    if (p[j].second == c)
                        lo = min(lo, y[j]), hi = max(hi, y[j]), q++;
                if (q > 0 && hi - lo + 1 != q) return;
            }
            melhor = min(melhor, custo);
            return;
        }
        for (y[i] = -n; y[i] <= teto + n; y[i]++)
            if (find(y.begin(), y.begin() + i, y[i]) == y.begin() + i)
                tenta(i + 1, custo + abs(p[i].first - y[i]));
    };
    tenta(0, 0);
    return melhor;
}

ll dp_por_posicao(Pessoas p, int teto) {
    sort(p.begin(), p.end());
    int n = p.size(), larg = teto + 2 * n + 1, todas = 0;
    vector<vector<int>> x(8);
    for (auto [xi, c] : p) x[c].push_back(xi + n), todas |= 1 << c;
    // custo[c][s]: a cor c ocupa s, s + 1, ...
    vector<vector<ll>> custo(8, vector<ll>(larg + 1, 0));
    for (int c = 0; c < 8; c++)
        for (int s = 0; s <= larg; s++)
            for (int j = 0; j < (int)x[c].size(); j++)
                custo[c][s] += abs(x[c][j] - (s + j));
    // dp[m][s]: as cores de m ocupam só posições menores que s.
    const ll INF = 1e18;
    vector<vector<ll>> dp(256, vector<ll>(larg + 1, INF));
    for (ll& v : dp[0]) v = 0;
    for (int m = 1; m < 256; m++) {
        if (m & ~todas) continue;
        for (int s = 1; s <= larg; s++) {
            dp[m][s] = dp[m][s - 1];
            for (int c = 0; c < 8; c++) {
                int ini = s - (int)x[c].size();
                if ((m >> c & 1) && ini >= 0)
                    dp[m][s] = min(dp[m][s],
                                   dp[m ^ 1 << c][ini] + custo[c][ini]);
            }
        }
    }
    return dp[todas][larg];
}

Pessoas sorteia(mt19937& rng, int n, int teto, int cores) {
    set<int> xs;
    while ((int)xs.size() < n) xs.insert(rng() % (teto + 1));
    Pessoas p;
    for (int x : xs) p.push_back({x, rng() % cores});
    shuffle(p.begin(), p.end(), rng);
    return p;
}

string entrada(const Pessoas& p) {
    string e = to_string(p.size()) + "\n";
    for (auto [x, c] : p) e += to_string(x) + " " + to_string(c + 1) + "\n";
    return e;
}

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 1000; caso++) {
        int n = rng() % 4 + 1, teto = n + rng() % 5;
        Pessoas p = sorteia(rng, n, teto, rng() % 3 + 1);
        ll certo = todos_os_destinos(p, teto);
        assert(certo == dp_por_posicao(p, teto));
        assert(roda(entrada(p)) == to_string(certo) + "\n");
    }
    for (int caso = 0; caso < 1500; caso++) {
        int cores = caso < 1400 ? rng() % 6 + 1 : 8;
        int n = rng() % 24 + 1, teto = n + rng() % 60;
        Pessoas p = sorteia(rng, n, teto, cores);
        assert(roda(entrada(p)) == to_string(dp_por_posicao(p, teto)) + "\n");
    }
}
