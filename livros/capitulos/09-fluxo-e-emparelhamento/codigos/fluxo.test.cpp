#include "edmonds-karp.cpp"
#include "fluxo-aplicacoes.cpp"
int main() {
    mt19937 rng(241);
    for (int t = 0; t < 500; t++) {
        int n = 2 + rng() % 7, m = rng() % 16, s = 0, tt = n - 1;
        vector<array<ll, 3>> es;
        for (int i = 0; i < m; i++) es.push_back({(ll)(rng() % n), (ll)(rng() % n), (ll)(rng() % 10)});
        EdmondsKarp ek(n);
        Dinic d(n);
        for (auto [u, v, c] : es) ek.add(u, v, c), d.add(u, v, c);
        // força bruta: menor corte s-t
        ll corte = LLONG_MAX;
        for (int S = 0; S < (1 << n); S++) {
            if (!(S >> s & 1) || (S >> tt & 1)) continue;
            ll c = 0;
            for (auto [u, v, cap] : es) if ((S >> u & 1) && !(S >> v & 1)) c += cap;
            corte = min(corte, c);
        }
        ll f = d.maxflow(s, tt);
        assert(ek.maxflow(s, tt) == corte && f == corte);
        auto lado = d.lado_s(s);
        assert(lado[s] && !lado[tt]);
        ll c = 0;
        for (auto [u, v, cap] : es) if (lado[u] && !lado[v]) c += cap;
        assert(c == corte);
        // caminhos disjuntos em arestas
        vector<pii> ar;
        for (auto [u, v, cap] : es) ar.push_back({(int)u, (int)v});
        auto cs = caminhos_disjuntos(n, ar, s, tt);
        Dinic d1(n);
        for (auto [u, v] : ar) d1.add(u, v, 1);
        assert(sz(cs) == d1.maxflow(s, tt));
        multiset<pii> resto(all(ar));
        for (auto& cam : cs) {
            assert(cam.front() == s && cam.back() == tt);
            for (int i = 0; i + 1 < sz(cam); i++) {
                auto it = resto.find({cam[i], cam[i + 1]});
                assert(it != resto.end());
                resto.erase(it);
            }
        }
        // seleção de projetos
        int k = 1 + rng() % 8;
        vll lucro(k);
        for (ll& x : lucro) x = (ll)(rng() % 21) - 10;
        vector<pii> req;
        for (int i = 0; i < (int)(rng() % 10); i++) req.push_back({(int)(rng() % k), (int)(rng() % k)});
        ll best = 0;
        for (int S = 0; S < (1 << k); S++) {
            bool ok = true;
            for (auto [a, b] : req) if ((S >> a & 1) && !(S >> b & 1)) ok = false;
            if (!ok) continue;
            ll l = 0;
            for (int i = 0; i < k; i++) if (S >> i & 1) l += lucro[i];
            best = max(best, l);
        }
        auto [lm, esc] = selecao_projetos(lucro, req);
        assert(lm == best);
        ll l = 0;
        for (int i = 0; i < k; i++) if (esc[i]) l += lucro[i];
        for (auto [a, b] : req) assert(!esc[a] || esc[b]);
        assert(l == best);
    }
}
