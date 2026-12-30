// Problema F: todas as árvores rotuladas com n <= 6 e 1000 aleatórias com
// n <= 9, contra o jogo jogado por força bruta (com memorização); depois,
// um caminho com n máximo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/f.cpp"
#undef main

using Arestas = vector<pair<int, int>>;

string bruta(int n, const Arestas& e) {
    vector<int> viz(n);
    for (auto [u, v] : e) viz[u] |= 1 << v, viz[v] |= 1 << u;
    // Estado: raiz atual, vértices vivos e vértices que já foram raiz.
    map<array<int, 3>, bool> memo;
    function<bool(int, int, int)> vence = [&](int r, int vivos, int usados) {
        auto [it, novo] = memo.insert({{r, vivos, usados}, false});
        if (!novo) return it->second;
        bool ok = false;
        for (int v = 0; v < n && !ok; v++) {
            if (!(viz[r] & vivos & (1 << v))) continue;
            // Muda a raiz para v.
            if (!(usados >> v & 1)) ok |= !vence(v, vivos, usados | 1 << v);
            // Apaga a subárvore de v: tudo que se alcança sem passar por r.
            int sub = 1 << v;
            for (int volta = 0; volta < n; volta++)
                for (int u = 0; u < n; u++)
                    if (sub >> u & 1) sub |= viz[u] & vivos & ~(1 << r);
            ok |= !vence(r, vivos & ~sub, usados);
        }
        return memo[{r, vivos, usados}] = ok;
    };
    string lista;
    int k = 0;
    for (int r = 0; r < n; r++)
        if (!vence(r, (1 << n) - 1, 1 << r))
            k++, lista += to_string(r + 1) + " ";
    if (k == 0) return "Alice\n";
    return "Bob\n" + to_string(k) + "\n" + lista + "\n";
}

void confere(int n, const Arestas& e) {
    string s = "1\n" + to_string(n) + "\n";
    for (auto [u, v] : e)
        s += to_string(u + 1) + " " + to_string(v + 1) + "\n";
    assert(roda(s) == bruta(n, e));
}

int main() {
    for (int n = 2; n <= 6; n++) {
        // Todo conjunto de n-1 arestas que forma uma árvore.
        Arestas todas;
        for (int u = 0; u < n; u++)
            for (int v = u + 1; v < n; v++) todas.push_back({u, v});
        for (int s = 0; s < 1 << todas.size(); s++) {
            if (__builtin_popcount(s) != n - 1) continue;
            Arestas e;
            for (int i = 0; i < (int)todas.size(); i++)
                if (s >> i & 1) e.push_back(todas[i]);
            int visto = 1;
            for (int volta = 0; volta < n; volta++)
                for (auto [u, v] : e)
                    if ((visto >> u & 1) || (visto >> v & 1))
                        visto |= 1 << u | 1 << v;
            if (visto == (1 << n) - 1) confere(n, e);
        }
    }
    mt19937 rng(2272);
    for (int caso = 0; caso < 1000; caso++) {
        int n = 7 + rng() % 3;
        vector<int> nome(n);
        iota(nome.begin(), nome.end(), 0);
        shuffle(nome.begin(), nome.end(), rng);
        Arestas e;
        for (int i = 1; i < n; i++) e.push_back({nome[i], nome[rng() % i]});
        confere(n, e);
    }

    // Caminho 1-2-...-n: só as pontas têm grau ímpar. Com n par, os n-2 do
    // meio formam pares e Alice vence; com n ímpar, Bob escolhe os pares.
    for (int n : {500000, 499999}) {
        string s = "1\n" + to_string(n) + "\n", lista;
        for (int i = 1; i < n; i++)
            s += to_string(i) + " " + to_string(i + 1) + "\n";
        for (int i = 2; i < n; i += 2) lista += to_string(i) + " ";
        string certo = n % 2 == 0 ? "Alice\n"
                                  : "Bob\n" + to_string(n / 2) + "\n" + lista + "\n";
        assert(roda(s) == certo);
    }
}
