// Problema B: verificador (qualquer ordem das letras é aceita), nos
// exemplos oficiais e em textos aleatórios.
#include "scripts/teste_solucao.hpp"
#include "../codigos/b.cpp"
#undef main

void verifica(const string& s) {
    string t = roda(s + "\n");
    assert(!t.empty() && t.back() == '\n');
    t.pop_back();
    for (char c = 'a'; c <= 'z'; c++) {
        bool aparece = s.find(c) != string::npos;
        assert(count(t.begin(), t.end(), c) == (aparece ? 1 : 0));
    }
    for (char c : t) assert('a' <= c && c <= 'z');
}

int main() {
    for (string s : {"programming", "mississippi", "atcoderbeginnercontest"})
        verifica(s);
    mt19937 rng(1);
    for (int caso = 0; caso < 3000; caso++) {
        int n = rng() % 100 + 1, letras = rng() % 26 + 1;
        string s(n, 'a');
        for (char& c : s) c = 'a' + rng() % letras;
        verifica(s);
    }
}
