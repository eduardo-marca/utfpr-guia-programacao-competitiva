// Problema D: grades aleatórias pequenas contra uma BFS a partir de cada
// célula, e grades compridas com H * W = 5 * 10^5.
#include "scripts/teste_solucao.hpp"
#include "../codigos/d.cpp"
#undef main

int bruta(int h, int w, int k, const vector<string>& s) {
    auto segura = [&](int i, int j) {
        for (int c = 0; c < w; c++) if (s[i][c] == '#') return false;
        for (int l = 0; l < h; l++) if (s[l][j] == '#') return false;
        return true;
    };
    int total = 0;
    for (int o = 0; o < h * w; o++) {
        if (s[o / w][o % w] == '#') continue;
        vector<int> d(h * w, -1), fila = {o};
        d[o] = 0;
        bool achou = false;
        for (size_t f = 0; f < fila.size() && !achou; f++) {
            int i = fila[f] / w, j = fila[f] % w;
            if (d[fila[f]] <= k && segura(i, j)) achou = true;
            for (int v = 0; v < h * w; v++)
                if (abs(v / w - i) + abs(v % w - j) == 1 && d[v] == -1 &&
                    s[v / w][v % w] == '.') {
                    d[v] = d[fila[f]] + 1;
                    fila.push_back(v);
                }
        }
        total += achou;
    }
    return total;
}

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 20000; caso++) {
        int h = 1 + rng() % 6, w = 1 + rng() % 6;
        int k = caso % 2 ? rng() % (h * w) : min<int>(h * w - 1, rng() % 4);
        int bombas = rng() % 5;
        vector<string> s(h, string(w, '.'));
        while (bombas--) s[rng() % h][rng() % w] = '#';
        string ent = to_string(h) + " " + to_string(w) + " " + to_string(k) +
                     "\n";
        for (auto& l : s) ent += l + "\n";
        assert(roda(ent) == to_string(bruta(h, w, k, s)) + "\n");
    }
    // Uma única linha, sem e com bomba.
    const int n = 500000;
    string livre(n, '.'), linha = livre;
    linha[n / 2] = '#';
    string cab = "1 " + to_string(n) + " " + to_string(n - 1) + "\n";
    assert(roda(cab + livre + "\n") == to_string(n) + "\n");
    assert(roda(cab + linha + "\n") == "0\n");
    // Bombas em toda a linha 1, menos na coluna 1. A única célula segura é
    // a (2,1).
    const int w = 250000;
    string topo(w, '#');
    topo[0] = '.';
    string ent = "2 " + to_string(w) + " 0\n" + topo + "\n" + string(w, '.');
    assert(roda(ent + "\n") == "1\n");
    ent = "2 " + to_string(w) + " 1000\n" + topo + "\n" + string(w, '.');
    // A própria (2,1), a de cima e mais 1000 à direita.
    assert(roda(ent + "\n") == "1002\n");
}
