// Problema E: todos os pares de sequências com n, m <= 5, contra a
// simulação de todas as intercalações; depois, valores máximos.
#include "scripts/teste_solucao.hpp"
#include "../codigos/e.cpp"
#undef main

string bruta(const string& s, const string& t) {
    int n = s.size(), m = t.size();
    vector<set<int>> lidos(n + m);
    // Executa a partir do estado (i comandos de s, j de t, valor na célula).
    function<void(int, int, int)> executa = [&](int i, int j, int celula) {
        if (i == n && j == m) return;
        int agora = i + j + 1;
        if (i < n) {
            if (s[i] == 'R') lidos[i].insert(celula);
            executa(i + 1, j, s[i] == 'W' ? agora : celula);
        }
        if (j < m) {
            if (t[j] == 'R') lidos[n + j].insert(celula);
            executa(i, j + 1, t[j] == 'W' ? agora : celula);
        }
    };
    executa(0, 0, 0);
    string r;
    for (int i = 0; i < n + m; i++) {
        if (i == n) r += "\n";
        if ((i < n ? s[i] : t[i - n]) == 'R')
            r += to_string(lidos[i].size()) + " ";
    }
    return r + "\n";
}

string entrada(const string& s, const string& t) {
    return "1\n" + to_string(s.size()) + " " + to_string(t.size()) + "\n" + s +
           "\n" + t + "\n";
}

int main() {
    vector<string> todas;
    for (int n = 1; n <= 5; n++)
        for (int b = 0; b < (1 << n) - 1; b++) {  // sem a que só tem W
            string s(n, 'R');
            for (int i = 0; i < n; i++)
                if (b >> i & 1) s[i] = 'W';
            todas.push_back(s);
        }
    for (auto& s : todas)
        for (auto& t : todas) assert(roda(entrada(s, t)) == bruta(s, t));

    // Tamanho máximo: s só com READ e t = WRR...R. O i-ésimo READ de s lê 0
    // ou de 1 a i; os de t leem de 1 a n+1.
    int n = 200000;
    string s(n, 'R'), t(n, 'R'), certo;
    t[0] = 'W';
    for (int i = 1; i <= n; i++) certo += to_string(i + 1) + " ";
    certo += "\n";
    for (int i = 1; i < n; i++) certo += to_string(n + 1) + " ";
    assert(roda(entrada(s, t)) == certo + "\n");
}
