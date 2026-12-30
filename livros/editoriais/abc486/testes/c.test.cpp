// Problema C: todas as entradas com n <= 9, contra uma busca em largura
// pelos conjuntos de lâmpadas acesas.
#include "scripts/teste_solucao.hpp"
#include "../codigos/c.cpp"
#undef main

int main() {
    for (int n = 2; n <= 9; n++)
        for (int k = 1; k < n; k++) {
            vector<int> ops;  // toda operação possível, como máscara
            for (int i = 0; i < n; i++)
                for (int j = i, mask = 0; j < n; j += k)
                    ops.push_back(mask |= 1 << j);
            // Lâmpadas nunca se apagam: dist[] vale para todo alvo, pois
            // o caminho até ele só passa por subconjuntos dele.
            vector<int> dist(1 << n, -1), fila = {0};
            dist[0] = 0;
            for (int i = 0; i < (int)fila.size(); i++)
                for (int op : ops) {
                    int y = fila[i] | op;
                    if (dist[y] < 0)
                        dist[y] = dist[fila[i]] + 1, fila.push_back(y);
                }
            for (int alvo = 0; alvo < 1 << n; alvo++) {
                string s;
                for (int i = 0; i < n; i++) s += alvo >> i & 1 ? 'o' : '.';
                assert(roda(to_string(n) + " " + to_string(k) + "\n" + s +
                            "\n") == to_string(dist[alvo]) + "\n");
            }
        }
}
