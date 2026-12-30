// Problema D: contra Dijkstra com custo (total, operações) nos vetores
// possíveis, com as operações exatamente como no enunciado. Todos os
// vetores com n <= 4 e valores de 0 a 4; depois, valores extremos.
#include "scripts/teste_solucao.hpp"
#include "../codigos/d.cpp"
#undef main

int main() {
    for (int n = 2; n <= 4; n++) {
        // Só as diferenças importam: o estado é o vetor menos o mínimo.
        // Toda operação tem inversa de mesmo custo, então partimos do vetor
        // com tudo igual. Diferenças até 7 dão folga além dos valores 0 a 4.
        map<vector<int>, pair<int, int>> dist;
        using Estado = pair<pair<int, int>, vector<int>>;
        priority_queue<Estado, vector<Estado>, greater<>> fila;
        fila.push({{0, 0}, vector<int>(n, 0)});
        while (!fila.empty()) {
            auto [d, a] = fila.top();
            fila.pop();
            if (!dist.insert({a, d}).second) continue;
            for (int travados = 1; travados < (1 << n); travados++)
                for (int passo : {-1, 1}) {
                    vector<int> b = a;
                    for (int i = 0; i < n; i++)
                        if (!(travados >> i & 1)) b[i] += passo;
                    int menor = *min_element(b.begin(), b.end());
                    for (int& v : b) v -= menor;
                    if (*max_element(b.begin(), b.end()) > 7) continue;
                    int k = __builtin_popcount(travados);
                    fila.push({{d.first + k, d.second + 1}, b});
                }
        }

        int total = 1;
        for (int i = 0; i < n; i++) total *= 5;
        string entrada = to_string(total) + "\n", esperado;
        for (int c = 0; c < total; c++) {
            vector<int> a(n);
            for (int i = 0, r = c; i < n; i++, r /= 5) a[i] = r % 5;
            entrada += to_string(n) + "\n";
            for (int v : a) entrada += to_string(v - 2) + " ";
            entrada += "\n";
            int menor = *min_element(a.begin(), a.end());
            for (int& v : a) v -= menor;
            auto [custo, ops] = dist.at(a);
            esperado += to_string(custo) + " " + to_string(ops) + "\n";
        }
        assert(roda(entrada) == esperado);
    }

    // Metade em -10^9 e metade em 10^9: custo 10^5 * 2 * 10^9.
    int n = 200000;
    string v;
    for (int i = 0; i < n; i++) v += i % 2 ? "1000000000 " : "-1000000000 ";
    assert(roda("1\n" + to_string(n) + "\n" + v) ==
           "200000000000000 2000000000\n");
}
