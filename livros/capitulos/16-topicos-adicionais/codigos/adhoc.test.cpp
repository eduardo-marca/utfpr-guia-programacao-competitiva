#include "josephus.cpp"
#include "paridade.cpp"
#include "simulacao-ciclo.cpp"
int josephus_bruto(int n, int k) {
    vi v(n);
    iota(all(v), 0);
    int pos = 0;
    while (sz(v) > 1) {
        pos = (pos + k - 1) % sz(v);
        v.erase(v.begin() + pos);
    }
    return v[0];
}
int main() {
    for (int n = 1; n <= 60; n++)
        for (int k = 1; k <= 8; k++) assert(josephus(n, k) == josephus_bruto(n, k));
    for (int n = 1; n <= 300; n++) assert(josephus2(n) == josephus_bruto(n, 2));
    // paridade contra contagem de inversões
    mt19937 rng(20);
    for (int t = 0; t < 500; t++) {
        int n = 1 + rng() % 9;
        vi p(n);
        iota(all(p), 0), shuffle(all(p), rng);
        int inv = 0;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) inv += p[i] > p[j];
        assert(paridade(p) == inv % 2);
    }
    // quebra-cabeça 2 x 3 e 3 x 3: BFS a partir do resolvido
    for (auto [r, c] : vector<pii>{{2, 3}, {3, 2}, {2, 2}, {3, 3}}) {
        vi alvo(r * c);
        iota(all(alvo), 1), alvo.back() = 0;
        set<vi> alc = {alvo};
        queue<vi> q;
        q.push(alvo);
        while (!q.empty()) {
            vi s = q.front(); q.pop();
            int z = find(all(s), 0) - s.begin(), zi = z / c, zj = z % c;
            int di[] = {1, -1, 0, 0}, dj[] = {0, 0, 1, -1};
            for (int d = 0; d < 4; d++) {
                int ni = zi + di[d], nj = zj + dj[d];
                if (ni < 0 || nj < 0 || ni >= r || nj >= c) continue;
                vi u = s;
                swap(u[z], u[ni * c + nj]);
                if (alc.insert(u).second) q.push(u);
            }
        }
        vi s(r * c);
        iota(all(s), 0);
        do {
            vector<vi> g(r, vi(c));
            for (int i = 0; i < r * c; i++) g[i / c][i % c] = s[i];
            assert(resolvivel(g) == (bool)alc.count(s));
        } while (next_permutation(all(s)));
    }
    // simulação: x -> (a x + b) mod m, comparada com a simulação direta
    for (int t = 0; t < 300; t++) {
        ll m = 1 + rng() % 50, a = rng() % m, b = rng() % m, x0 = rng() % m;
        ll K = rng() % 2000;
        auto f = [&](ll x) { return (a * x + b) % m; };
        ll x = x0;
        for (ll i = 0; i < K; i++) x = f(x);
        assert(simula(x0, K, f) == x);
    }
    assert(simula(0LL, (ll)1e18, [](ll x) { return (x + 1) % 7; }) == (ll)(1e18) % 7);
}
