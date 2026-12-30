// Problema D: todas as strings com N <= 10 e strings aleatórias com N <= 40
// contra o teste de todos os cortes; e ABCABC... com N = 3 * 10^5, em que a
// resposta tem fórmula.
#include "scripts/teste_solucao.hpp"
#include "../codigos/d.cpp"
#undef main

bool completa(const string& s) {
    return s.find('A') != string::npos && s.find('B') != string::npos &&
           s.find('C') != string::npos;
}

void testa(const string& s) {
    int n = s.size(), total = 0;
    for (int i = 1; i < n; i++)
        for (int j = i + 1; j < n; j++)
            total += completa(s.substr(0, i)) &&
                     completa(s.substr(i, j - i)) && completa(s.substr(j));
    assert(roda(to_string(n) + "\n" + s + "\n") == to_string(total) + "\n");
}

int main() {
    for (int n = 3; n <= 10; n++) {
        int total = 1;
        for (int i = 0; i < n; i++) total *= 3;
        for (int e = 0; e < total; e++) {
            string s;
            for (int i = 0, x = e; i < n; i++, x /= 3) s += char('A' + x % 3);
            testa(s);
        }
    }
    mt19937 rng(1);
    for (int caso = 0; caso < 2000; caso++) {
        string s(3 + rng() % 38, 'A');
        for (char& ch : s) ch = char('A' + rng() % 3);
        testa(s);
    }
    // Em ABCABC..., um pedaço serve se e só se tem tamanho 3 ou mais.
    const long long n = 300000;
    string s;
    for (int i = 0; i < n; i++) s += char('A' + i % 3);
    long long esperado = (n - 7) * (n - 8) / 2;
    assert(esperado > INT_MAX);
    assert(roda(to_string(n) + "\n" + s + "\n") == to_string(esperado) + "\n");
}
