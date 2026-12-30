// Problema F: contra uma BFS em todas as formas de cortar os bolos, com
// cortes de meia em meia unidade, e casos com N = 20.
#include "scripts/teste_solucao.hpp"
#include "../codigos/f.cpp"
#undef main

// Dá para repartir as fatias (em ordem decrescente) entre as pessoas?
bool reparte(const vector<int>& v, size_t i, vector<int>& falta) {
    if (i == v.size()) return true;  // a soma total já garante o resto
    for (size_t p = 0; p < falta.size(); p++) {
        if (falta[p] < v[i]) continue;
        falta[p] -= v[i];
        bool ok = reparte(v, i + 1, falta);
        falta[p] += v[i];
        if (ok) return true;
    }
    return false;
}

int main() {
    mt19937 rng(1);
    int casos = 0;
    while (casos < 400) {
        const int n = 1 + rng() % 5, m = 1 + rng() % 5;
        vector<int> a(n);
        int s = 0;
        for (int& x : a) s += x = 1 + rng() % 4;
        if (s % m || s > 10) continue;
        casos++;
        string e = to_string(n) + " " + to_string(m) + "\n";
        for (int& x : a) {
            e += to_string(x) + " ";
            x *= 2;  // passa a medir em meias unidades
        }
        sort(a.rbegin(), a.rend());
        map<vector<int>, int> dist{{a, 0}};
        queue<vector<int>> fila;
        fila.push(a);
        int resposta = -1;
        while (resposta < 0) {
            vector<int> v = fila.front();
            fila.pop();
            vector<int> falta(m, 2 * s / m);
            if (reparte(v, 0, falta)) {
                resposta = dist[v];
                break;
            }
            for (size_t i = 0; i < v.size(); i++)
                for (int x = 1; x < v[i]; x++) {
                    vector<int> w = v;
                    w[i] -= x;
                    w.push_back(x);
                    sort(w.rbegin(), w.rend());
                    if (dist.emplace(w, dist[v] + 1).second) fila.push(w);
                }
        }
        assert(roda(e + "\n") == to_string(resposta) + "\n");
    }

    string iguais;
    for (int i = 0; i < 20; i++) iguais += "1000000000 ";
    assert(roda("20 100\n" + iguais + "\n") == "80\n");
    assert(roda("20 20\n" + iguais + "\n") == "0\n");
    // Citados no texto: o exemplo e o caso em que o guloso erra.
    assert(roda("5 4\n3 7 4 6 20\n") == "1\n");
    assert(roda("6 3\n1 2 7 9 8 3\n") == "0\n");
}
