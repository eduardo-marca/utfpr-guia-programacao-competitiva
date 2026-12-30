// Problema D: aceita várias respostas. Confere a saída pintando as células
// e compara a existência com a tentativa de todos os pares de carimbos.
#include "scripts/teste_solucao.hpp"
#include "../codigos/d.cpp"
#undef main

using Conj = set<Celula>;

Conj pinta(const Conj& s, const vector<Celula>& ops) {
    Conj r;
    for (auto [kr, kc] : ops)
        for (auto [x, y] : s) r.insert({x + kr, y + kc});
    return r;
}

bool existe(const Conj& s, const Conj& t) {  // coordenadas de 1 a 4
    vector<Celula> ks;  // carimbos que não saem de t
    for (int r = -3; r <= 3; r++)
        for (int c = -3; c <= 3; c++) {
            Conj p = pinta(s, {{r, c}});
            if (includes(t.begin(), t.end(), p.begin(), p.end()))
                ks.push_back({r, c});
        }
    for (auto k1 : ks)
        for (auto k2 : ks)
            if (pinta(s, {k1, k2}) == t) return true;
    return false;
}

// Roda a solução e diz se ela achou um jeito; se achou, confere.
bool resolve(const Conj& s, const Conj& t, mt19937& rng) {
    vector<Celula> vs(s.begin(), s.end()), vt(t.begin(), t.end());
    shuffle(vs.begin(), vs.end(), rng);
    shuffle(vt.begin(), vt.end(), rng);
    ostringstream e;
    e << vs.size() << ' ' << vt.size() << '\n';
    for (auto [r, c] : vs) e << r << ' ' << c << '\n';
    for (auto [r, c] : vt) e << r << ' ' << c << '\n';
    istringstream saida(roda(e.str()));
    int x;
    assert(saida >> x);
    if (x == -1) return false;
    assert(0 <= x && x <= 2);
    vector<Celula> ops(x);
    for (auto& [r, c] : ops) assert(saida >> r >> c);
    assert(pinta(s, ops) == t);
    return true;
}

int main() {
    mt19937 rng(1);
    // Exemplos oficiais.
    assert(resolve({{2, 1}, {1, 2}, {2, 3}},
                   {{1, 3}, {2, 2}, {3, 1}, {2, 4}, {3, 3}}, rng));
    assert(!resolve({{1, 1}, {1, 2}}, {{1, 1}, {1, 2}, {2, 1}}, rng));
    assert(!resolve({{1, 1}, {1, 2}, {1, 3}, {1, 4}, {2, 1}},
                    {{1, 1}, {1, 2}, {1, 3}, {1, 4}, {1, 5}, {1, 6},
                     {2, 1}, {2, 2}, {2, 3}}, rng));

    int sim = 0, nao = 0;
    for (int caso = 0; caso < 20000; caso++) {
        Conj s, t;
        int n = rng() % 5 + 1;
        while ((int)s.size() < n) s.insert({rng() % 3 + 1, rng() % 3 + 1});
        // t: dois carimbos de verdade, às vezes com uma célula trocada.
        t = pinta(s, {{rng() % 2, rng() % 2}, {rng() % 2, rng() % 2}});
        if (rng() % 2) {
            Celula x(rng() % 4 + 1, rng() % 4 + 1);
            if (!t.erase(x)) t.insert(x);
        }
        if (t.empty()) continue;
        bool ok = existe(s, t);
        (ok ? sim : nao)++;
        assert(resolve(s, t, rng) == ok);
    }
    assert(sim > 1000 && nao > 1000);

    // Tamanho máximo: um quadrado cheio e o mesmo quadrado ao lado.
    Conj s, t;
    for (int i = 0; i < 100000; i++) {
        s.insert({i / 300 + 1, i % 300 + 1});
        t.insert({i / 300 + 1, i % 300 + 1});
        t.insert({i / 300 + 1, i % 300 + 301});
    }
    assert(resolve(s, t, rng));
}
