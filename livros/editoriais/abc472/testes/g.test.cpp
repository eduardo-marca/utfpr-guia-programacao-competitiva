// Problema G: grades aleatórias com até 12 células contra a busca em todos
// os estados alcançáveis pelas operações.
#include "scripts/teste_solucao.hpp"
#include "../codigos/g.cpp"
#undef main

int bruta(int h, int w, const vector<string>& g) {
    int inicio = 0;
    for (int v = 0; v < h * w; v++)
        if (g[v / w][v % w] != '#') inicio |= 1 << v;
    set<int> visto = {inicio};
    vector<int> fila = {inicio};
    int melhor = INT_MIN;
    for (size_t f = 0; f < fila.size(); f++) {
        int e = fila[f], valor = 0;  // e: células que ainda não são '#'
        for (int v = 0; v < h * w; v++)
            if (e >> v & 1) valor += g[v / w][v % w] == '+' ? 1 : -1;
        melhor = max(melhor, valor);
        for (int v = 0; v < h * w; v++) {
            if (!(e >> v & 1)) continue;
            int novo = e;
            function<void(int)> apaga = [&](int c) {
                novo &= ~(1 << c);
                if (c % w > 0 && novo >> (c - 1) & 1) apaga(c - 1);
                if (c % w < w - 1 && novo >> (c + 1) & 1) apaga(c + 1);
                if (c + w < h * w && novo >> (c + w) & 1) apaga(c + w);
            };
            apaga(v);
            if (visto.insert(novo).second) fila.push_back(novo);
        }
    }
    return melhor;
}

string entrada(const vector<string>& g) {
    string ent = to_string(g.size()) + " " + to_string(g[0].size()) + "\n";
    for (auto& l : g) ent += l + "\n";
    return ent;
}

int main() {
    // A grade do texto em que nenhuma operação sozinha compensa.
    vector<string> texto = {"--#--", "#+++#"};
    assert(bruta(2, 5, texto) == 0 && roda(entrada(texto)) == "0\n");

    mt19937 rng(1);
    for (int caso = 0; caso < 20000; caso++) {
        int h = 1 + rng() % 6, w = 1 + rng() % min(6, 12 / h);
        int pesos = rng() % 4;
        vector<string> g(h, string(w, '#'));
        for (auto& l : g)
            for (char& c : l) c = string("+-##+-+-+--+-++-#").at(
                rng() % (pesos == 0 ? 3 : pesos == 1 ? 8 : 17));
        assert(roda(entrada(g)) == to_string(bruta(h, w, g)) + "\n");
    }
    // 30 x 30 com resposta conhecida.
    vector<string> g(30, string(30, '+'));
    assert(roda(entrada(g)) == "900\n");
    g.assign(30, string(30, '-'));
    assert(roda(entrada(g)) == "0\n");
    for (int i = 15; i < 30; i++) g[i] = string(30, '+');
    assert(roda(entrada(g)) == "0\n");
    g[0] = string(30, '+');
    assert(roda(entrada(g)) == "60\n");
}
