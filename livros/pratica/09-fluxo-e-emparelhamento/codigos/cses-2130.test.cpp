// Verificador: k caminhos válidos de 1 a n, sem repetir arestas, com o
// total impresso; o total é o mínimo, achado testando os subconjuntos de
// arestas que comportam fluxo k (força bruta).
#include "scripts/teste_solucao.hpp"
#include "cses-2130.cpp"
#undef main
#include "fluxo-bruto.hpp"

int main() {
    {   // armadilha do texto: o guloso das rotas mais curtas acha só 1
        string ex = "8 9 2\n1 2\n2 3\n3 8\n1 4\n4 5\n5 3\n2 6\n6 7\n7 8\n";
        assert(roda(ex).substr(0, 2) == "8\n");
        vector<pii> ar = {{1, 2}, {2, 3}, {3, 8}, {1, 4}, {4, 5}, {5, 3},
                          {2, 6}, {6, 7}, {7, 8}};
        auto bfs = [&](const vector<pii>& es) {  // pai de cada vértice
            vi pai(9, 0), fila = {1};
            pai[1] = 1;
            for (int i = 0; i < sz(fila); i++)
                for (auto [u, v] : es)
                    if (u == fila[i] && !pai[v]) pai[v] = u, fila.push_back(v);
            return pai;
        };
        vi pai = bfs(ar);
        vi cam = {8};
        while (cam.back() != 1) cam.push_back(pai[cam.back()]);
        assert((cam == vi{8, 3, 2, 1}));        // a mais curta: 1 2 3 8
        vector<pii> resto;
        for (auto e : ar)
            if (e != pii{1, 2} && e != pii{2, 3} && e != pii{3, 8}) resto.push_back(e);
        assert(bfs(resto)[8] == 0);             // sem ela, 8 inalcançável
    }
    mt19937 rng(2130);
    for (int t = 0; t < 400; t++) {
        int n = rng() % 5 + 2, m = rng() % 9 + 1, k = rng() % 3 + 1;
        vector<pii> ar(m);
        for (auto& [a, b] : ar) {
            a = rng() % n + 1, b = rng() % n + 1;
            while (b == a) b = rng() % n + 1;
        }
        if (t == 0) n = 6, m = 8, k = 2,
            ar = {{1, 2}, {1, 3}, {2, 6}, {3, 4}, {4, 6}, {1, 5}, {5, 4}, {2, 3}};
        string in = to_string(n) + " " + to_string(m) + " " + to_string(k) + "\n";
        for (auto [a, b] : ar) in += to_string(a) + " " + to_string(b) + "\n";
        int best = INT_MAX;
        for (int S = 0; S < (1 << m); S++) {
            if (__builtin_popcount(S) >= best) continue;
            vector<vll> cap(n + 1, vll(n + 1, 0));
            for (int i = 0; i < m; i++)
                if (S >> i & 1) cap[ar[i].first][ar[i].second]++;
            if (fluxo_bruto(cap, 1, n) >= k) best = __builtin_popcount(S);
        }
        if (t == 0) assert(best == 5);
        istringstream out(roda(in));
        ll c;
        out >> c;
        if (best == INT_MAX) { assert(c == -1); continue; }
        assert(c == best);
        map<pii, int> mult;
        for (auto e : ar) mult[e]++;
        ll tot = 0;
        for (int i = 0; i < k; i++) {
            int L;
            out >> L;
            vi cm(L);
            for (int& x : cm) out >> x;
            assert(cm[0] == 1 && cm.back() == n);
            for (int j = 0; j + 1 < L; j++) assert((--mult[{cm[j], cm[j + 1]}] >= 0));
            tot += L - 1;
        }
        assert(tot == c);
    }
}
