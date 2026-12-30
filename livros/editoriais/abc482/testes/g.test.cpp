// Problema G: contra todos os subconjuntos de arestas; depois, grafos
// grandes com resposta conhecida ou calculada por fluxo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/g.cpp"
#undef main

using Arestas = vector<pair<int, int>>;

string entrada(const vector<int>& a, const Arestas& ar) {
    ostringstream e;
    e << a.size() << ' ' << ar.size() << '\n';
    for (int x : a) e << x << ' ';
    e << '\n';
    for (auto [u, v] : ar) e << u + 1 << ' ' << v + 1 << '\n';
    return e.str();
}

int main() {
    mt19937 rng(1);
    for (int rodada = 0; rodada < 300; rodada++) {
        string e = "10\n", s;
        for (int caso = 0; caso < 10; caso++) {
            int n = rng() % 6 + 2;
            vector<int> a(n);
            for (int& x : a) x = rng() % min(n - 1, 3) + 1;
            Arestas ar;
            for (int u = 0; u < n; u++)
                for (int v = u + 1; v < n; v++) ar.push_back({u, v});
            shuffle(ar.begin(), ar.end(), rng);
            ar.resize(min<int>(rng() % ar.size() + 1, 12));
            int melhor = 0;
            for (int m = 0; m < 1 << ar.size(); m++) {
                vector<int> grau(n);
                bool ok = true;
                for (size_t i = 0; i < ar.size(); i++)
                    if (m >> i & 1) {
                        ok = ok && ++grau[ar[i].first] <= a[ar[i].first];
                        ok = ok && ++grau[ar[i].second] <= a[ar[i].second];
                    }
                if (ok) melhor = max(melhor, __builtin_popcount(m));
            }
            e += entrada(a, ar);
            s += to_string(melhor) + "\n";
        }
        assert(roda(e) == s);
    }

    // Grafos completos com soma dos A_i igual a 500.
    for (int n : {500, 250, 100, 50}) {
        Arestas ar;
        for (int u = 0; u < n; u++)
            for (int v = u + 1; v < n; v++) ar.push_back({u, v});
        auto ini = chrono::steady_clock::now();
        assert(roda("1\n" + entrada(vector<int>(n, 500 / n), ar)) == "250\n");
        cerr << "n = " << n << ": "
             << chrono::duration<double>(chrono::steady_clock::now() - ini)
                    .count() << " s\n";
    }

    // Bipartidos aleatórios: a resposta é um fluxo máximo com arestas de
    // capacidade 1, calculado com caminhos aumentantes.
    for (int caso = 0; caso < 20; caso++) {
        int l = 60, n = 120;
        vector<int> a(n);
        for (int& x : a) x = rng() % 7 + 1;
        while (accumulate(a.begin(), a.end(), 0) > 500) {
            int i = rng() % n;
            if (a[i] > 1) a[i]--;
        }
        Arestas ar;
        int fonte = n, sorv = n + 1;
        vector<vector<int>> cap(n + 2, vector<int>(n + 2));
        int dens = rng() % 8 + 2;
        for (int u = 0; u < l; u++)
            for (int v = l; v < n; v++)
                if ((int)(rng() % 100) < dens) {
                    ar.push_back({u, v});
                    cap[u][v] = 1;
                }
        for (int v = 0; v < n; v++)
            (v < l ? cap[fonte][v] : cap[v][sorv]) = a[v];
        int fluxo = 0;
        while (true) {
            vector<char> visto(n + 2);
            function<bool(int)> dfs = [&](int u) {
                if (u == sorv) return true;
                visto[u] = true;
                for (int v = 0; v < n + 2; v++)
                    if (!visto[v] && cap[u][v] > 0 && dfs(v)) {
                        cap[u][v]--, cap[v][u]++;
                        return true;
                    }
                return false;
            };
            if (!dfs(fonte)) break;
            fluxo++;
        }
        assert(roda("1\n" + entrada(a, ar)) == to_string(fluxo) + "\n");
    }
}
