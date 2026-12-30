// Problema E: contra uma busca em todos os vetores alcançáveis, em casos
// aleatórios com n <= 6; depois, valores máximos.
#include "scripts/teste_solucao.hpp"
#include "../codigos/e.cpp"
#undef main

int main() {
    // Exemplo do texto em que só aplicar operações que melhoram não basta.
    assert(roda("1\n4\n-5 6 0 1\n") == "10\n");

    mt19937 rng(2278);
    string entrada, esperado;
    const int casos = 3000;
    for (int caso = 0; caso < casos; caso++) {
        int n = rng() % 6 + 1;
        vector<int> a(n);
        for (int& v : a) v = (int)(rng() % 11) - 5;
        entrada += to_string(n) + "\n";
        for (int v : a) entrada += to_string(v) + " ";
        entrada += "\n";

        set<vector<int>> vistos = {a};
        queue<vector<int>> fila;
        fila.push(a);
        int melhor = INT_MIN;
        while (!fila.empty()) {
            a = fila.front();
            fila.pop();
            melhor = max(melhor, accumulate(a.begin(), a.end(), 0));
            for (int i = 0; i + 1 < n; i++) {
                vector<int> b = a;
                b[i] = -a[i + 1], b[i + 1] = -a[i];
                if (vistos.insert(b).second) fila.push(b);
            }
        }
        esperado += to_string(melhor) + "\n";
    }
    assert(roda(to_string(casos) + "\n" + entrada) == esperado);

    int n = 200000;
    string v;
    for (int i = 0; i < n; i++) v += "1000000000 ";
    assert(roda("1\n" + to_string(n) + "\n" + v) == "200000000000000\n");
}
