// Problema G: todos os pares D <= N <= 400 contra a contagem direta de
// divisores; e valores até 10^18 contra uma solução que não supõe nada
// sobre a ordem dos expoentes.
#include "scripts/teste_solucao.hpp"
#include "../codigos/g.cpp"
#undef main

ll conta(ll x) {  // só para x cujos primos são todos pequenos
    ll r = 1;
    for (ll p = 2; p < 1000 && p <= x; p++) {
        int e = 0;
        while (x % p == 0) x /= p, e++;
        r *= e + 1;
    }
    assert(x == 1);
    return r;
}

// Maior número de divisores até n com expoente de p até teto. Primo a
// primo, guarda só os pares (x, divisores) que nenhum outro supera nas duas
// medidas.
ll fronteira(ll n, ll p, int teto) {
    vector<pair<ll, ll>> f = {{1, 1}};
    for (ll q : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53,
                 59, 61}) {
        vector<pair<ll, ll>> g;
        for (auto [x, d] : f)
            for (int e = 0; q != p || e <= teto; e++) {
                g.push_back({x, d * (e + 1)});
                if (x > n / q) break;
                x *= q;
            }
        sort(g.begin(), g.end());
        f.clear();
        for (auto [x, d] : g)
            if (f.empty() || d > f.back().second) f.push_back({x, d});
    }
    return f.back().second;
}

vector<ll> resolve(const vector<pair<ll, ll>>& casos) {
    ostringstream ent;
    ent << casos.size() << '\n';
    for (auto [n, d] : casos) ent << n << ' ' << d << '\n';
    istringstream sai(roda(ent.str()));
    vector<ll> r(casos.size());
    for (size_t i = 0; i < r.size(); i++) {
        assert(sai >> r[i]);
        assert(1 <= r[i] && r[i] <= casos[i].first);
        assert(r[i] % casos[i].second != 0);
    }
    return r;
}

int main() {
    vector<int> div(401);
    for (int i = 1; i <= 400; i++)
        for (int j = i; j <= 400; j += i) div[j]++;
    vector<pair<ll, ll>> casos;
    for (int n = 2; n <= 400; n++)
        for (int d = 2; d <= n; d++) casos.push_back({n, d});
    vector<ll> r = resolve(casos);
    for (size_t c = 0; c < casos.size(); c++) {
        int melhor = 0;
        for (int x = 1; x <= casos[c].first; x++)
            if (x % casos[c].second != 0) melhor = max(melhor, div[x]);
        assert(div[r[c]] == melhor);
    }

    // N grande e D com fatores primos até 61, conhecidos pelo teste.
    mt19937_64 rng(1);
    const vector<int> P = {2,  3,  5,  7,  11, 13, 17, 19, 23,
                           29, 31, 37, 41, 43, 47, 53, 59, 61};
    for (int caso = 0; caso < 300; caso++) {
        ll n = caso % 3 == 0 ? (ll)1e18 : 2 + rng() % (ll)pow(10, 3 + caso % 16);
        int usa = 1 + rng() % P.size();
        ll d = 1;
        map<int, int> expoente;
        for (int k = rng() % 25; k >= 0; k--) {
            int p = P[rng() % usa];
            if (d <= n / p) d *= p, expoente[p]++;
        }
        if (d == 1) d = 2, expoente[2] = 1;
        ll esperado = 0;
        for (auto [p, e] : expoente)
            esperado = max(esperado, fronteira(n, p, e - 1));
        assert(conta(resolve({{n, d}})[0]) == esperado);
    }

    // Exemplos do enunciado e do texto.
    r = resolve({{10, 2}, {17, 4}, {2026, 919}, {1000000000000, 48}});
    assert(conta(r[0]) == 3 && conta(r[1]) == 4 && conta(r[2]) == conta(1680) &&
           conta(r[3]) == conta(843291048600));
}
