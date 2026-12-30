// Problema G: contra o menor tamanho em que um emparelhamento de posições
// com valores atende a todas as demandas.
#include "scripts/teste_solucao.hpp"
#include "../codigos/g.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 3000; caso++) {
        int n = rng() % 5 + 1, maxa = rng() % 12 + n;
        set<int> valores;
        while ((int)valores.size() < n) valores.insert(rng() % maxa + 1);
        vector<int> a(valores.begin(), valores.end());
        vector<int> vagas;  // valor a[i] repetido b[i] vezes
        string e = to_string(n) + "\n";
        for (int x : a) {
            int b = rng() % 5 + 1;
            vagas.insert(vagas.end(), b, x);
            e += to_string(x) + " " + to_string(b) + "\n";
        }

        // Acrescenta uma posição por vez e procura um caminho aumentante
        // a partir dela (algoritmo de Kuhn).
        vector<int> pos(vagas.size(), 0);  // posição usada por cada vaga
        vector<bool> visto;
        function<bool(int)> aumenta = [&](int k) {
            for (size_t v = 0; v < vagas.size(); v++) {
                if (k % vagas[v] != 0 || visto[v]) continue;
                visto[v] = true;
                if (pos[v] == 0 || aumenta(pos[v])) {
                    pos[v] = k;
                    return true;
                }
            }
            return false;
        };
        size_t cheias = 0;
        int tam = 0;
        while (cheias < vagas.size()) {
            tam++;
            visto.assign(vagas.size(), false);
            cheias += aumenta(tam);
        }
        assert(roda(e) == to_string(tam) + "\n");
    }
}
