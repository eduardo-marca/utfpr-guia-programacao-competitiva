// Problema A: todas as permutações com n <= 6 e todo k, contra a melhor
// troca encontrada por força bruta. O problema aceita qualquer resposta
// ótima, então conferimos o valor obtido, e não os índices.
#include "scripts/teste_solucao.hpp"
#include "../codigos/a.cpp"
#undef main

int valor(const vector<int>& a, int k) {  // k-ésimo maior MEX de prefixo
    vector<int> f;
    set<int> vistos;
    int mex = 0;
    for (int v : a) {
        vistos.insert(v);
        while (vistos.count(mex)) mex++;
        f.push_back(mex);
    }
    sort(f.rbegin(), f.rend());
    return f[k - 1];
}

void confere(const vector<int>& a, int k, istream& saida) {
    int n = a.size(), melhor = valor(a, k);
    bool sem_troca = true;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            auto b = a;
            swap(b[i], b[j]);
            if (valor(b, k) > melhor) melhor = valor(b, k), sem_troca = false;
        }
    int i, j;
    saida >> i;
    if (i == -1) {
        assert(sem_troca);
        return;
    }
    saida >> j;
    assert(!sem_troca && 1 <= i && i <= n && 1 <= j && j <= n && i != j);
    auto b = a;
    swap(b[i - 1], b[j - 1]);
    assert(valor(b, k) == melhor);
}

int main() {
    // Exemplo oficial.
    vector<pair<vector<int>, int>> casos = {
        {{0, 1, 2, 3, 4}, 1}, {{2, 0, 1}, 2}, {{0, 2, 1, 4, 3}, 2}};
    for (int n = 2; n <= 6; n++) {
        vector<int> a(n);
        iota(a.begin(), a.end(), 0);
        do
            for (int k = 1; k <= n; k++) casos.push_back({a, k});
        while (next_permutation(a.begin(), a.end()));
    }
    string e = to_string(casos.size()) + "\n";
    for (auto& [a, k] : casos) {
        e += to_string(a.size()) + " " + to_string(k) + "\n";
        for (int v : a) e += to_string(v) + " ";
        e += "\n";
    }
    istringstream saida(roda(e));
    for (auto& [a, k] : casos) confere(a, k, saida);
}
