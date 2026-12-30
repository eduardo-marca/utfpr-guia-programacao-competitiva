// Problema F: grafos e strings aleatórios com N <= 6 contra a geração de
// todas as strings alcançáveis com um número par de trocas, e casos com
// N = 2 * 10^5 em que a resposta é conhecida.
#include "scripts/teste_solucao.hpp"
#include "../codigos/f.cpp"
#undef main

string entrada(const string& s, const vector<pair<int, int>>& ar) {
    string ent = to_string(s.size()) + " " + to_string(ar.size()) + "\n";
    ent += s + "\n";
    for (auto [a, b] : ar)
        ent += to_string(a + 1) + " " + to_string(b + 1) + "\n";
    return ent;
}

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 3000; caso++) {
        int n = rng() % 5 + 2, letras = rng() % 2 ? 26 : rng() % 6 + 1;
        string s(n, 'a');
        for (char& c : s) c = 'a' + rng() % letras;
        vector<pair<int, int>> todas, ar;
        for (int a = 0; a < n; a++)
            for (int b = a + 1; b < n; b++) todas.push_back({a, b});
        shuffle(todas.begin(), todas.end(), rng);
        int m = rng() % min<int>(todas.size(), n) + 1;
        ar.assign(todas.begin(), todas.begin() + m);

        // Estados (string, paridade do número de trocas). Quem é alcançado
        // com 2t trocas também é com 2t + 2: basta desfazer uma troca.
        set<pair<string, int>> visto = {{s, 0}};
        queue<pair<string, int>> fila;
        fila.push({s, 0});
        while (!fila.empty()) {
            auto [t, par] = fila.front();
            fila.pop();
            for (auto [a, b] : ar) {
                string u = t;
                swap(u[a], u[b]);
                if (visto.insert({u, 1 - par}).second) fila.push({u, 1 - par});
            }
        }
        int esperado = 0;
        for (auto& e : visto) esperado += e.second == 0;
        assert(roda(entrada(s, ar)) == to_string(esperado) + "\n");
    }

    // Caminho com N = 2 * 10^5 e um único 'b': ele pode parar em qualquer
    // posição.
    const int n = 200000;
    vector<pair<int, int>> caminho;
    for (int i = 0; i + 1 < n; i++) caminho.push_back({i, i + 1});
    string s(n, 'a');
    assert(roda(entrada(s, caminho)) == "1\n");
    s[777] = 'b';
    assert(roda(entrada(s, caminho)) == to_string(n) + "\n");

    // As 26 letras numa componente só: 26!/2 = 3 * 4 * ... * 26.
    string alfabeto;
    for (char c = 'a'; c <= 'z'; c++) alfabeto += c;
    caminho.resize(25);
    long long esperado = 1;
    for (int i = 3; i <= 26; i++) esperado = esperado * i % 998244353;
    assert(roda(entrada(alfabeto, caminho)) == to_string(esperado) + "\n");
}
