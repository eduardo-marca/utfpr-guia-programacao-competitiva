// Problema G: contra a simulação dos pulsos, um a um, até algum estado se
// repetir, em árvores aleatórias com n <= 8; depois, árvores grandes.
#include "scripts/teste_solucao.hpp"
#include "../codigos/g.cpp"
#undef main

vector<vector<int>> filhos;
void pulso(int u, string& s) {
    if (s[u] == '0') {
        s[u] = '1';
        return;
    }
    s[u] = '0';
    for (int v : filhos[u]) pulso(v, s);
}

int main() {
    // Exemplos do texto: a árvore da figura e a subtração com empréstimo.
    assert(roda("1\n4\n1 2\n1 3\n2 4\n0100\n0011\n") == "2\n");
    assert(roda("1\n2\n1 2\n10\n00\n") == "3\n");

    mt19937 rng(2278);
    string entrada, esperado;
    const int casos = 6000;
    int possiveis = 0;
    for (int caso = 0; caso < casos; caso++) {
        int n = rng() % 8 + 1, janela = rng() % 3 + 1;
        filhos.assign(n, {});
        entrada += to_string(n) + "\n";
        for (int v = 1; v < n; v++) {
            // janela pequena gera árvores mais altas
            int p = max(0, v - 1 - (int)(rng() % janela));
            filhos[p].push_back(v);
            entrada += to_string(p + 1) + " " + to_string(v + 1) + "\n";
        }
        string x(n, '0'), y;
        for (char& c : x) c = '0' + rng() % 2;
        y = x;
        if (rng() % 2) {
            for (char& c : y) c = '0' + rng() % 2;
        } else {  // alvo alcançável
            for (int k = rng() % 300; k > 0; k--) pulso(0, y);
        }
        entrada += x + "\n" + y + "\n";

        set<string> vistos;
        int pulsos = 0;
        while (x != y && vistos.insert(x).second) pulso(0, x), pulsos++;
        possiveis += x == y;
        esperado += to_string(x == y ? pulsos : -1) + "\n";
    }
    assert(possiveis > 1000 && possiveis < casos - 500);
    assert(roda(to_string(casos) + "\n" + entrada) == esperado);

    // Caminho com n = 200000, tudo 0 -> só a folha em 1: 2^(n-1) pulsos.
    int n = 200000;
    long long pot = 1;
    string e = "1\n" + to_string(n) + "\n";
    for (int i = 1; i < n; i++) {
        pot = pot * 2 % 998244353;
        e += to_string(i) + " " + to_string(i + 1) + "\n";
    }
    string zeros(n, '0'), folha = zeros;
    folha.back() = '1';
    assert(roda(e + zeros + "\n" + folha + "\n") == to_string(pot) + "\n");
    // Tudo 1 -> tudo 0: um único pulso percorre o caminho inteiro.
    assert(roda(e + string(n, '1') + "\n" + zeros + "\n") == "1\n");
    // Estrela com todas as folhas em 1: 2 pulsos.
    e = "1\n" + to_string(n) + "\n";
    for (int i = 2; i <= n; i++) e += "1 " + to_string(i) + "\n";
    folha = string(n, '1');
    folha[0] = '0';
    assert(roda(e + zeros + "\n" + folha + "\n") == "2\n");
}
