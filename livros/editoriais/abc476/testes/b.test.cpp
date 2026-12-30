// Problema B: todos os pares com N <= 4 e letras de "a" a "c", contra a troca
// de cada * por todas as letras; e casos com N = 100.
#include "scripts/teste_solucao.hpp"
#include "../codigos/b.cpp"
#undef main

// Troca o primeiro * por cada letra possível e compara no fim.
bool existe_troca(const string& s, string t) {
    size_t p = t.find('*');
    if (p == string::npos) return s == t;
    for (char ch = 'a'; ch <= 'c'; ch++) {
        t[p] = ch;
        if (existe_troca(s, t)) return true;
    }
    return false;
}

string pergunta(const string& s, const string& t) {
    return roda(to_string(s.size()) + "\n" + s + "\n" + t + "\n");
}

int main() {
    for (int n = 1; n <= 4; n++) {
        int ns = 1, nt = 1;
        for (int i = 0; i < n; i++) ns *= 3, nt *= 4;
        for (int es = 0; es < ns; es++)
            for (int et = 0; et < nt; et++) {
                string s, t;
                for (int i = 0, x = es, y = et; i < n; i++, x /= 3, y /= 4) {
                    s += "abc"[x % 3];
                    t += "abc*"[y % 4];
                }
                assert(pergunta(s, t) == (existe_troca(s, t) ? "Yes\n" : "No\n"));
            }
    }
    string s(100, 'z'), t(100, '*');
    assert(pergunta(s, t) == "Yes\n");
    t[99] = 'z';
    assert(pergunta(s, t) == "Yes\n");
    t[99] = 'y';
    assert(pergunta(s, t) == "No\n");
}
