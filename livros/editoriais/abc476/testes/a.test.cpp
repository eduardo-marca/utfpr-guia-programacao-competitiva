// Problema A: todas as palavras de até 3 letras e palavras aleatórias de até
// 10. A resposta T é conferida pelas propriedades dela: termina em "er",
// começa com S e tem uma ou duas letras a mais, conforme o fim de S.
#include "scripts/teste_solucao.hpp"
#include "../codigos/a.cpp"
#undef main

void testa(const string& s) {
    string t = roda(s + "\n");
    assert(t.back() == '\n');
    t.pop_back();
    assert(t.size() == s.size() + (s[s.size() - 1] == 'e' ? 1 : 2));
    assert(t.compare(0, s.size(), s) == 0);
    assert(t.substr(t.size() - 2) == "er");
}

int main() {
    for (char a = 'a'; a <= 'z'; a++) {
        testa({a});
        for (char b = 'a'; b <= 'z'; b++) {
            testa({a, b});
            for (char c = 'a'; c <= 'z'; c++) testa({a, b, c});
        }
    }
    mt19937 rng(1);
    for (int caso = 0; caso < 2000; caso++) {
        string s(1 + rng() % 10, 'e');
        for (char& ch : s)
            if (rng() % 2) ch = char('a' + rng() % 26);
        testa(s);
    }
}
