// Problema E: verifica o ciclo impresso. Usa os exemplos, todos os grafos
// conexos com N <= 6 (a existência é comparada com todas as pinturas em
// duas cores) e casos com N ou M = 2 * 10^5.
#include "scripts/teste_solucao.hpp"
#include "../codigos/e.cpp"
#undef main

struct Caso {
    int n;
    vector<pair<int, int>> ar;
    int existe;  // 1: há ciclo ímpar; 0: não há; -1: calcular
};

bool bipartido(const Caso& c) {
    for (int cor = 0; cor < 1 << c.n; cor++) {
        bool ok = true;
        for (auto [a, b] : c.ar)
            if ((cor >> (a - 1) & 1) == (cor >> (b - 1) & 1)) ok = false;
        if (ok) return true;
    }
    return false;
}

void confere(const vector<Caso>& casos) {
    string ent = to_string(casos.size()) + "\n";
    for (auto& c : casos) {
        ent += to_string(c.n) + " " + to_string(c.ar.size()) + "\n";
        for (auto [a, b] : c.ar)
            ent += to_string(a) + " " + to_string(b) + "\n";
    }
    istringstream saida(roda(ent));
    for (auto& c : casos) {
        int k;
        assert(saida >> k);
        bool existe = c.existe == -1 ? !bipartido(c) : c.existe;
        assert((k != -1) == existe);
        if (k == -1) continue;
        assert(k >= 3 && k % 2 == 1);
        vector<int> v(k);
        for (int& x : v) assert(saida >> x);
        assert((int)set<int>(v.begin(), v.end()).size() == k);
        set<pair<int, int>> ar;
        for (auto [a, b] : c.ar) ar.insert({a, b}), ar.insert({b, a});
        for (int i = 0; i < k; i++) assert(ar.count({v[i], v[(i + 1) % k]}));
    }
    string resto;
    assert(!(saida >> resto));
}

int main() {
    // O exemplo oficial.
    {
        ifstream f("editoriais/abc472/testes/e-1.in");
        int t;
        assert(f >> t);
        vector<Caso> casos(t);
        for (auto& c : casos) {
            int m;
            f >> c.n >> m;
            c.ar.resize(m);
            for (auto& [a, b] : c.ar) f >> a >> b;
            c.existe = -1;
        }
        casos[3].existe = 1;  // N = 9
        confere(casos);
    }
    for (int n = 2; n <= 6; n++) {
        vector<pair<int, int>> todas;
        for (int a = 1; a <= n; a++)
            for (int b = a + 1; b <= n; b++) todas.push_back({a, b});
        vector<Caso> casos;
        for (int e = 1; e < 1 << todas.size(); e++) {
            Caso c{n, {}, -1};
            vector<int> comp(n + 1);
            iota(comp.begin(), comp.end(), 0);
            for (size_t i = 0; i < todas.size(); i++)
                if (e >> i & 1) {
                    c.ar.push_back(todas[i]);
                    int de = comp[todas[i].first], para = comp[todas[i].second];
                    for (int& x : comp) if (x == de) x = para;
                }
            if (count(comp.begin() + 1, comp.end(), comp[1]) == n)
                casos.push_back(c);
        }
        confere(casos);
    }
    // Ciclos longos, par e ímpar, e um grafo bipartido denso com e sem uma
    // aresta a mais.
    for (int n : {199999, 200000}) {
        Caso c{n, {}, n % 2};
        for (int i = 1; i <= n; i++) c.ar.push_back({i, i % n + 1});
        confere({c});
    }
    Caso c{894, {}, 0};
    for (int a = 1; a <= 447; a++)
        for (int b = 448; b <= 894; b++) c.ar.push_back({a, b});
    confere({c});
    c.ar.push_back({500, 800});
    c.existe = 1;
    confere({c});
}
