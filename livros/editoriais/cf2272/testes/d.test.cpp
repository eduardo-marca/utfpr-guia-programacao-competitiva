// Problema D: 3000 florestas aleatórias com até 6 vértices, contra todas as
// formas de completar a árvore. O problema aceita qualquer resposta ótima,
// então conferimos o tamanho do conjunto independente máximo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/d.cpp"
#undef main

using Arestas = vector<pair<int, int>>;

int independente(int n, const Arestas& e) {
    int melhor = 0;
    for (int s = 0; s < 1 << n; s++) {
        bool ok = true;
        for (auto [u, v] : e) ok &= !((s >> u & 1) && (s >> v & 1));
        if (ok) melhor = max(melhor, __builtin_popcount(s));
    }
    return melhor;
}

bool arvore(int n, const Arestas& e) {
    vector<int> comp(n);
    iota(comp.begin(), comp.end(), 0);
    for (auto [u, v] : e) {
        int a = comp[u], b = comp[v];
        if (a == b) return false;
        for (int& c : comp) if (c == a) c = b;
    }
    return (int)e.size() == n - 1;
}

// Confere uma resposta e devolve o conjunto independente obtido.
int obtido(const vector<int>& tam, Arestas e, const string& saida) {
    vector<int> base = {0};
    for (int t : tam) base.push_back(base.back() + t);
    istringstream in(saida);
    int k = tam.size(), a, u, b, v;
    for (int i = 0; i < k - 1; i++) {
        assert(in >> a >> u >> b >> v);
        assert(1 <= a && a <= k && 1 <= b && b <= k);
        assert(1 <= u && u <= tam[a - 1] && 1 <= v && v <= tam[b - 1]);
        e.push_back({base[a - 1] + u - 1, base[b - 1] + v - 1});
    }
    assert(!(in >> a));
    assert(arvore(base[k], e));
    return independente(base[k], e);
}

int main() {
    // Exemplo oficial.
    assert(obtido({1, 1}, {}, roda("1\n2\n1\n1\n")) == 1);
    assert(obtido({3, 1}, {{0, 1}, {0, 2}},
                  roda("1\n2\n3\n1 2\n1 3\n1\n")) == 3);

    mt19937 rng(2272);
    auto sorteia = [&](int l, int r) { return int(rng() % (r - l + 1)) + l; };
    for (int caso = 0; caso < 3000; caso++) {
        int n = sorteia(2, 6), k = sorteia(2, n);
        vector<int> tam(k, 1);
        for (int i = 0; i < n - k; i++) tam[sorteia(0, k - 1)]++;
        string e = "1\n" + to_string(k) + "\n";
        Arestas dadas;
        int base = 0;
        for (int t : tam) {
            e += to_string(t) + "\n";
            vector<int> nome(t);
            iota(nome.begin(), nome.end(), 0);
            shuffle(nome.begin(), nome.end(), rng);
            for (int i = 1; i < t; i++) {
                int u = nome[i], v = nome[sorteia(0, i - 1)];
                e += to_string(u + 1) + " " + to_string(v + 1) + "\n";
                dadas.push_back({base + u, base + v});
            }
            base += t;
        }

        Arestas todas;
        for (int u = 0; u < n; u++)
            for (int v = u + 1; v < n; v++) todas.push_back({u, v});
        int melhor = 0;
        for (int s = 0; s < 1 << todas.size(); s++) {
            if (__builtin_popcount(s) != k - 1) continue;
            Arestas tudo = dadas;
            for (int i = 0; i < (int)todas.size(); i++)
                if (s >> i & 1) tudo.push_back(todas[i]);
            if (arvore(n, tudo)) melhor = max(melhor, independente(n, tudo));
        }
        assert(obtido(tam, dadas, roda(e)) == melhor);
    }
}
