// Problema F: contra a construção de T caractere a caractere e o teste de
// todos os subconjuntos de F apagados.
#include "scripts/teste_solucao.hpp"
#include "../codigos/f.cpp"
#undef main

int main() {
    mt19937 rng(1);
    // Direções em coordenadas inteiras: (1, 0) e (0, 1) formam 60 graus.
    const int dx[] = {1, 0, -1, -1, 0, 1}, dy[] = {0, 1, 1, 0, -1, -1};
    int feitos = 0;
    while (feitos < 4000) {
        int tam = rng() % 8 + 1, k = rng() % 5;
        string s, t = "F";
        while ((int)s.size() < tam) s += "FFLR"[rng() % 4];
        for (int i = 0; i < k && t.size() < 5000; i++) {
            string novo;
            for (char c : t) novo += c == 'F' ? s : string(1, c);
            t = novo;
        }
        // T_k grande demais para construir: sorteia de novo.
        if (t.size() >= 5000) continue;
        int w = rng() % min<int>(t.size(), 40) + 1;

        vector<int> d;  // direção de cada F do prefixo
        int dir = 0;
        for (int i = 0; i < w; i++) {
            if (t[i] == 'F') d.push_back(dir);
            else dir = (dir + (t[i] == 'L' ? 1 : 5)) % 6;
        }
        if (d.size() > 14) continue;
        feitos++;

        int f = d.size(), melhor = f;
        for (int m = 0; m < 1 << f; m++) {  // m: os F mantidos
            int x = 0, y = 0;
            for (int i = 0; i < f; i++)
                if (m >> i & 1) x += dx[d[i]], y += dy[d[i]];
            if (x == 0 && y == 0)
                melhor = min(melhor, f - __builtin_popcount(m));
        }
        string e = s + "\n" + to_string(k) + " " + to_string(w) + "\n";
        assert(roda(e) == to_string(melhor) + "\n");
    }

    // T_100 é gigante, mas o prefixo é só de F: apaga todos.
    assert(roda(string(100, 'F') + "\n100 1000000000000000000\n") ==
           "1000000000000000000\n");
}
