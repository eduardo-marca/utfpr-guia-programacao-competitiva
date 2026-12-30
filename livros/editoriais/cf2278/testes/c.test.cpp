// Problema C: contra uma busca exata em todas as sequências de operações,
// para todos os vetores com n <= 5 e massas até 4 (n <= 4) ou 3 (n = 5).
#include "scripts/teste_solucao.hpp"
#include "../codigos/c.cpp"
#undef main

map<vector<int>, int> memo;
int melhor(const vector<int>& a) {
    if (a.size() == 1) return a[0];
    auto it = memo.find(a);
    if (it != memo.end()) return it->second;
    int res = -1, k = a.size();
    for (int i = 0; i < k; i++)
        for (int x = 1; x < a[i]; x++) {
            vector<int> b = a;
            if (i > 0) b[i - 1] += x;
            if (i + 1 < k) b[i + 1] += a[i] - x;
            b.erase(b.begin() + i);
            res = max(res, melhor(b));
        }
    return memo[a] = res;
}

int main() {
    // Exemplos citados no texto.
    assert(melhor({1, 2, 1}) == 3 && melhor({1, 1, 2}) == 2);
    assert(melhor({3, 1, 1, 2}) == 4);

    for (int n = 2; n <= 5; n++) {
        int maximo = n <= 4 ? 4 : 3;
        vector<int> a(n, 1);
        string entrada, esperado;
        int casos = 0;
        while (true) {
            casos++;
            entrada += to_string(n) + "\n";
            for (int v : a) entrada += to_string(v) + " ";
            entrada += "\n";
            esperado += to_string(melhor(a)) + "\n";
            int i = 0;
            while (i < n && a[i] == maximo) a[i++] = 1;
            if (i == n) break;
            a[i]++;
        }
        assert(roda(to_string(casos) + "\n" + entrada) == esperado);
    }

    int n = 200000;
    string v;
    for (int i = 0; i < n; i++) v += "1000 ";
    assert(roda("1\n" + to_string(n) + "\n" + v) == "199999999\n");
}
