// Problema E: a saída é conferida condição por condição, e a existência é
// comparada com todas as sequências, com N <= 5. Inclui os exemplos
// oficiais, que aceitam várias respostas, e casos com N e Q máximos.
#include "scripts/teste_solucao.hpp"
#include "../codigos/e.cpp"
#undef main

using Cond = vector<array<int, 3>>;

bool vale(const vector<int>& a, const Cond& cond) {
    for (auto [t, u, v] : cond)
        if (a[u - 1] + t > a[v - 1]) return false;
    return true;
}

// Roda a solução, confere a sequência impressa e devolve se ela disse Yes.
bool confere(int n, const Cond& cond) {
    string e = to_string(n) + " " + to_string(cond.size()) + "\n";
    for (auto [t, u, v] : cond)
        e += to_string(t) + " " + to_string(u) + " " + to_string(v) + "\n";
    istringstream saida(roda(e));
    string veredito, resto;
    saida >> veredito;
    if (veredito == "Yes") {
        vector<int> a(n);
        for (int& x : a) {
            assert(saida >> x);
            assert(1 <= x && x <= n);
        }
        assert(vale(a, cond));
    } else {
        assert(veredito == "No");
    }
    assert(!(saida >> resto));
    return veredito == "Yes";
}

int main() {
    assert(confere(7, {{0, 1, 4}, {0, 2, 6}, {0, 3, 2}, {1, 3, 5},
                       {0, 4, 1}, {0, 4, 3}, {1, 5, 7}, {0, 6, 7}}));
    assert(!confere(1, {{1, 1, 1}}));
    assert(confere(15, {{0, 9, 8}, {1, 6, 1}, {0, 6, 8}, {0, 11, 1},
                        {0, 4, 2}, {1, 11, 12}, {0, 4, 14}, {1, 10, 1},
                        {0, 12, 12}, {1, 7, 12}, {1, 13, 1}, {1, 5, 9},
                        {1, 10, 14}, {1, 14, 1}, {1, 8, 12}, {0, 10, 12},
                        {1, 4, 15}, {1, 3, 9}, {0, 5, 14}, {0, 10, 2}}));

    mt19937 rng(478);
    int sim = 0, nao = 0;
    for (int caso = 0; caso < 5000; caso++) {
        int n = 1 + rng() % 5, q = 1 + rng() % 8;
        int estritas = rng() % 4;  // em quartos
        Cond cond(q);
        for (auto& [t, u, v] : cond) {
            t = (int)(rng() % 4) < estritas;
            u = 1 + rng() % n, v = 1 + rng() % n;
        }
        int total = 1;
        for (int i = 0; i < n; i++) total *= n;
        bool existe = false;
        for (int m = 0; m < total && !existe; m++) {
            vector<int> a;
            for (int i = 0, t = m; i < n; i++, t /= n) a.push_back(t % n + 1);
            existe = vale(a, cond);
        }
        assert(confere(n, cond) == existe);
        (existe ? sim : nao)++;
    }
    assert(sim > 500 && nao > 500);

    // Cadeia de N vértices com "<": só há uma resposta, 1, 2, ..., N.
    // Fechá-la com um "<=" a torna impossível; com tudo "<=", é possível.
    int n = 200000;
    Cond cadeia, ciclo;
    for (int i = 1; i < n; i++) {
        cadeia.push_back({1, i, i + 1});
        ciclo.push_back({0, i, i + 1});
    }
    assert(confere(n, cadeia));
    cadeia.push_back({0, n, 1});
    ciclo.push_back({0, n, 1});
    assert(!confere(n, cadeia));
    assert(confere(n, ciclo));
}
