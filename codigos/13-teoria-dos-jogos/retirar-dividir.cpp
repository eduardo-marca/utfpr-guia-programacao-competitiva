// Jogos de retirar e dividir pilhas. Usa mex do grundy.cpp.
#include "grundy.cpp"

// Jogo octal "0.d1d2d3..." (d = dígitos depois do ponto). Retirar k
// objetos de uma pilha (k = 1..|d|) é permitido se o dígito d_k tem o
// bit 1 (só se a pilha some), 2 (sobra uma pilha não vazia) ou 4 (o resto
// vira duas pilhas não vazias). Grundy de 0..n em O(n^2 |d|).
// Kayles = "77" (derruba 1 ou 2 pinos vizinhos); Dawson's Kayles = "07".
vi grundy_octal(const string& d, int n) {
    vi g(n + 1, 0);
    for (int x = 1; x <= n; x++) {
        vi viz;
        for (int k = 1; k <= sz(d) && k <= x; k++) {
            int c = d[k - 1] - '0', r = x - k;       // r: o que sobra
            if ((c & 1) && r == 0) viz.push_back(0);
            if ((c & 2) && r > 0) viz.push_back(g[r]);
            if (c & 4)
                for (int a = 1; 2 * a <= r; a++) viz.push_back(g[a] ^ g[r - a]);
        }
        g[x] = mex(viz);
    }
    return g;
}

// Grundy para n até 1e18 quando g(n) = g(n - p) para todo n >= ini + p.
// Kayles: ini = 71, p = 12. Dawson's Kayles: ini = 53, p = 34.
int grundy_periodico(const string& d, ll n, int ini, int p) {
    static map<string, vi> g;
    if (!g.count(d)) g[d] = grundy_octal(d, ini + p);
    return n < ini ? g[d][n] : g[d][ini + (n - ini) % p];
}
int kayles(ll n) { return grundy_periodico("77", n, 71, 12); }
int dawson(ll n) { return grundy_periodico("07", n, 53, 34); }

// Nim de Lasker: tira qualquer quantidade de uma pilha OU divide a pilha
// em duas não vazias (sem tirar nada). O(1).
ll lasker(ll x) {
    if (x % 4 == 3) return x + 1;
    if (x % 4 == 0 && x > 0) return x - 1;
    return x;
}
