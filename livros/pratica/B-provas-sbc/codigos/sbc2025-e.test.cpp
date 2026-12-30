// Contra os quadrados de todas as árvores com até 6 vértices (para os mapas
// aleatórios) e com árvores grandes de várias formas.
#include "scripts/teste_solucao.hpp"
#include "sbc2025-e.cpp"
#undef main

using Mapa = set<pii>;

Mapa quadrado(int n, const vector<pii>& arv) {
    vector<vi> g(n);
    Mapa q;
    auto poe = [&](int a, int b) { q.insert({min(a, b), max(a, b)}); };
    for (auto [a, b] : arv) g[a].push_back(b), g[b].push_back(a), poe(a, b);
    for (vi& v : g) for (int a : v) for (int b : v) if (a != b) poe(a, b);
    return q;
}

// a resposta é uma árvore cujo quadrado é o mapa?
bool valida(int n, const Mapa& mapa, const string& saida) {
    istringstream in(saida);
    vector<pii> arv;
    int a, b;
    while (in >> a >> b) arv.push_back({a - 1, b - 1});
    vi comp(n);
    iota(all(comp), 0);
    for (auto [x, y] : arv) {
        int cx = comp[x], cy = comp[y];
        if (cx == cy) return false;
        for (int& c : comp) if (c == cx) c = cy;
    }
    return sz(arv) == n - 1 && quadrado(n, arv) == mapa;
}

string entrada(int n, const Mapa& mapa, mt19937& rng) {
    vector<pii> e(all(mapa));
    shuffle(all(e), rng);
    string s = to_string(n) + " " + to_string(sz(e)) + "\n";
    for (auto [a, b] : e) {
        if (rng() % 2) swap(a, b);
        s += to_string(a + 1) + " " + to_string(b + 1) + "\n";
    }
    return s;
}

int main() {
    mt19937 rng(2025);
    // do texto: duas estrelas ligadas por um caminho; o meio tem 4 vizinhos
    {
        vector<pii> arv;
        for (int i = 0; i < 6; i++) arv.push_back({i, i + 1});
        for (int i = 0; i < 5; i++) arv.push_back({0, 7 + i}), arv.push_back({6, 12 + i});
        vi grau(17, 0);
        for (auto [a, b] : quadrado(17, arv)) grau[a]++, grau[b]++;
        assert(grau[3] == 4 && *min_element(grau.begin() + 7, grau.end()) == 6);
        assert(quadrado(4, {{0, 1}, {1, 2}, {2, 3}})
               == quadrado(4, {{0, 2}, {2, 1}, {1, 3}}));
    }
    for (int n = 3; n <= 6; n++) {
        // todas as árvores, por código de Prüfer
        set<Mapa> bons;
        int tot = 1;
        for (int i = 0; i < n - 2; i++) tot *= n;
        for (int cod = 0; cod < tot; cod++) {
            vi p, grau(n, 1);
            for (int i = 0, c = cod; i < n - 2; i++, c /= n) p.push_back(c % n);
            for (int x : p) grau[x]++;
            vector<pii> arv;
            for (int x : p) {
                int f = int(find(all(grau), 1) - grau.begin());
                arv.push_back({f, x});
                grau[f]--, grau[x]--;
            }
            int f = int(find(all(grau), 1) - grau.begin());
            grau[f]--;
            arv.push_back({f, int(find(all(grau), 1) - grau.begin())});
            bons.insert(quadrado(n, arv));
        }
        // todos os mapas conexos de n vértices
        vector<pii> pares;
        for (int a = 0; a < n; a++)
            for (int b = a + 1; b < n; b++) pares.push_back({a, b});
        for (int m = 0; m < 1 << sz(pares); m++) {
            Mapa mapa;
            vi comp(n);
            iota(all(comp), 0);
            for (int i = 0; i < sz(pares); i++)
                if (m >> i & 1) {
                    mapa.insert(pares[i]);
                    int x = comp[pares[i].first], y = comp[pares[i].second];
                    for (int& c : comp) if (c == x) c = y;
                }
            if (count(all(comp), comp[0]) < n) continue;
            string s = roda(entrada(n, mapa, rng));
            if (bons.count(mapa)) assert(valida(n, mapa, s));
            else assert(s == "*\n");
        }
    }
    // árvores maiores, inteiras e com uma aresta trocada
    for (int rep = 0; rep < 3000; rep++) {
        int n = int(rng() % 20) + 7, larg = int(rng() % n) + 1;
        vi nome(n);
        iota(all(nome), 0);
        shuffle(all(nome), rng);
        vector<pii> arv;
        for (int i = 1; i < n; i++)
            arv.push_back({nome[i], nome[max(0, i - 1 - int(rng() % larg))]});
        Mapa mapa = quadrado(n, arv);
        assert(valida(n, mapa, roda(entrada(n, mapa, rng))));
        int a = int(rng() % n), b = int(rng() % n);
        if (a == b) continue;
        pii e(min(a, b), max(a, b));
        if (!mapa.erase(e)) mapa.insert(e);
        string s = roda(entrada(n, mapa, rng));
        assert(s == "*\n" || valida(n, mapa, s));
    }
}
