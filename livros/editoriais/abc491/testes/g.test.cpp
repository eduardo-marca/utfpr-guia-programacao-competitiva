// Problema G: contra todas as formas de dar cada aresta a um dos K caminhos
// (ou a nenhum), com N <= 7. Confere também que a função é côncava.
#include "scripts/teste_solucao.hpp"
#include "../codigos/g.cpp"
#undef main

struct Aresta { int a, b; ll c; };

// As arestas formam um único caminho simples? Em uma árvore, basta serem
// conexas e nenhum vértice ter grau maior que 2.
bool caminho(const vector<Aresta>& v) {
    map<int, int> grau;
    for (auto& x : v) grau[x.a]++, grau[x.b]++;
    for (auto [u, g] : grau) if (g > 2) return false;
    return !v.empty() && grau.size() == v.size() + 1;  // sem ciclos: conexo
}

ll forca_bruta(const vector<Aresta>& ar, int k) {
    int m = ar.size();
    ll melhor = -1;
    vector<vector<Aresta>> grupo(k + 1);
    function<void(int, ll)> tenta = [&](int i, ll soma) {
        if (i == m) {
            if (soma <= melhor) return;
            for (int g = 1; g <= k; g++) if (!caminho(grupo[g])) return;
            melhor = soma;
            return;
        }
        for (int g = 0; g <= k; g++) {
            grupo[g].push_back(ar[i]);
            tenta(i + 1, soma + (g ? ar[i].c : 0));
            grupo[g].pop_back();
            if (g && grupo[g].empty()) break;  // grupos vazios são iguais
        }
    };
    tenta(0, 0);
    return melhor;
}

string texto(const vector<Aresta>& ar, int k) {
    string e = to_string(ar.size() + 1) + " " + to_string(k) + "\n";
    for (auto& x : ar)
        e += to_string(x.a) + " " + to_string(x.b) + " " + to_string(x.c) +
             "\n";
    return e;
}

int main() {
    mt19937 rng(1);
    string e, certo;
    int casos = 0;
    for (int arv = 0; arv < 1500; arv++) {
        int n = rng() % 6 + 2, teto = arv % 3 ? 10 : 1000000000;
        vector<Aresta> ar;
        for (int v = 2; v <= n; v++)
            ar.push_back({(int)(rng() % (v - 1)) + 1, v, rng() % teto + 1});
        vector<ll> f = {0};
        for (int k = 1; k < n; k++) {
            f.push_back(forca_bruta(ar, k));
            e += texto(ar, k);
            certo += to_string(f[k]) + "\n";
            casos++;
        }
        for (int k = 1; k + 1 < n; k++) assert(2 * f[k] >= f[k - 1] + f[k + 1]);
    }
    assert(roda(to_string(casos) + "\n" + e) == certo);

    // Terceiro exemplo do enunciado: a tabela do texto, para K = 1, 2, 3.
    const vector<Aresta> ex = {{1, 2, 10}, {1, 3, 10}, {1, 4, 5},
                               {4, 5, 10}, {4, 6, 10}};
    assert(forca_bruta(ex, 1) == 25);
    assert(forca_bruta(ex, 2) == 40);
    assert(forca_bruta(ex, 3) == 45);

    // N máximo. Linha: um caminho cobre tudo. Estrela: cada caminho leva
    // duas folhas.
    const int n = 100000;
    vector<Aresta> linha, estrela;
    for (int v = 2; v <= n; v++) {
        linha.push_back({v - 1, v, 1000000000});
        estrela.push_back({1, v, 1000000000});
    }
    assert(roda("1\n" + texto(linha, 1)) == "99999000000000\n");
    assert(roda("1\n" + texto(estrela, 777)) == "1554000000000\n");
}
