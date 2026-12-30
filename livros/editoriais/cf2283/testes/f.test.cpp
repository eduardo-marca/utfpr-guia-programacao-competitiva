// Problema F: contra o fecho transitivo. O segundo grafo mínimo tem uma
// aresta para cada par x -> y sem vértice intermediário.
#include "scripts/teste_solucao.hpp"
#include "../codigos/f.cpp"
#undef main

using Intervalos = vector<pair<int, int>>;  // de l e r, para i = 2, 3, ...

int alcance_minimo(const Intervalos& lr) {
    int n = lr.size() + 1;
    vector<vector<char>> vai(n + 1, vector<char>(n + 1, 0));
    for (int i = 2; i <= n; i++)
        for (int j = lr[i - 2].first; j <= lr[i - 2].second; j++)
            vai[j][i] = 1;
    for (int k = 1; k <= n; k++)
        for (int x = 1; x <= n; x++)
            for (int y = 1; y <= n; y++)
                if (vai[x][k] && vai[k][y]) vai[x][y] = 1;
    int total = 0;
    for (int x = 1; x <= n; x++)
        for (int y = 1; y <= n; y++) {
            bool precisa = vai[x][y];
            for (int k = 1; k <= n; k++) precisa &= !(vai[x][k] && vai[k][y]);
            total += precisa;
        }
    return total;
}

// Confere o próprio argumento: busca o menor número de arestas entre todos
// os grafos dirigidos com n <= 4 vértices e a mesma alcançabilidade.
int todos_os_grafos(const Intervalos& lr) {
    int n = lr.size() + 1;
    auto fecho = [&](vector<int> v) {  // v[x]: máscara dos alcançados
        for (int k = 0; k < n; k++)
            for (int x = 0; x < n; x++)
                if (v[x] >> k & 1) v[x] |= v[k];
        for (int x = 0; x < n; x++) v[x] &= ~(1 << x);
        return v;
    };
    vector<pair<int, int>> pares;
    for (int x = 0; x < n; x++)
        for (int y = 0; y < n; y++)
            if (x != y) pares.push_back({x, y});
    vector<int> alvo(n, 0);
    for (int i = 2; i <= n; i++)
        for (int j = lr[i - 2].first; j <= lr[i - 2].second; j++)
            alvo[j - 1] |= 1 << (i - 1);
    alvo = fecho(alvo);
    int melhor = INT_MAX;
    for (int m = 0; m < 1 << pares.size(); m++) {
        vector<int> v(n, 0);
        for (int i = 0; i < (int)pares.size(); i++)
            if (m >> i & 1) v[pares[i].first] |= 1 << pares[i].second;
        if (fecho(v) == alvo) melhor = min(melhor, __builtin_popcount(m));
    }
    return melhor;
}

int main() {
    vector<Intervalos> casos;
    // Todas as entradas com n <= 6.
    Intervalos lr;
    function<void(int, int)> gera = [&](int i, int n) {
        if (i > n) {
            casos.push_back(lr);
            return;
        }
        for (int l = 1; l < i; l++)
            for (int r = l; r < i; r++) {
                lr.push_back({l, r});
                gera(i + 1, n);
                lr.pop_back();
            }
    };
    for (int n = 2; n <= 6; n++) gera(2, n);
    for (auto& c : casos)
        if (c.size() <= 3) assert(alcance_minimo(c) == todos_os_grafos(c));

    mt19937 rng(1);
    for (int caso = 0; caso < 1500; caso++) {
        int n = rng() % 25 + 2, larg = rng() % 25 + 1;
        Intervalos c;
        for (int i = 2; i <= n; i++) {
            int r = rng() % (i - 1) + 1;
            int l = max(1, r - (int)(rng() % larg));
            c.push_back({l, r});
        }
        casos.push_back(c);
    }
    // Em lotes, porque t <= 10^4.
    for (size_t ini = 0; ini < casos.size(); ini += 10000) {
        size_t fim = min(casos.size(), ini + 10000);
        string e = to_string(fim - ini) + "\n", certo;
        for (size_t c = ini; c < fim; c++) {
            e += to_string(casos[c].size() + 1) + "\n";
            for (auto [l, r] : casos[c])
                e += to_string(l) + " " + to_string(r) + "\n";
            certo += to_string(alcance_minimo(casos[c])) + "\n";
        }
        assert(roda(e) == certo);
    }

    // Maior resposta possível em um caso fácil de contar: 1 aponta para
    // 2..h, e todos esses apontam para cada um dos n - h restantes.
    int n = 300000, h = n / 2;
    string e = "1\n" + to_string(n) + "\n";
    for (int i = 2; i <= n; i++)
        e += i <= h ? "1 1\n" : "2 " + to_string(h) + "\n";
    ll certo = (h - 1) + (ll)(h - 1) * (n - h);
    assert(certo == 22499999999LL);
    assert(roda(e) == to_string(certo) + "\n");
}
