// Problema D: todos os padrões de até 6 letras e uma amostra dos de 7. A
// existência de resposta vem de testar, por divisão, todos os números.
#include "scripts/teste_solucao.hpp"
#include "../codigos/d.cpp"
#undef main

// Troca cada símbolo pela ordem da primeira aparição: "motor" -> "abcbd".
string padrao(const string& s) {
    map<char, char> nome;
    string r;
    for (char c : s) {
        if (!nome.count(c)) {
            char novo = char('a' + nome.size());
            nome[c] = novo;
        }
        r += nome[c];
    }
    return r;
}

bool primo(int x) {
    if (x < 2) return false;
    for (int d = 2; d * d <= x; d++)
        if (x % d == 0) return false;
    return true;
}

int main() {
    set<string> todos, com_primo;
    for (int x = 1; x < 10000000; x++) {
        string p = padrao(to_string(x));
        todos.insert(p);
        if (!com_primo.count(p) && primo(x)) com_primo.insert(p);
    }
    assert(todos.size() == 1 + 2 + 5 + 15 + 52 + 203 + 877);
    int i = 0;
    for (const string& p : todos) {
        if (p.size() == 7 && com_primo.count(p) && i++ % 10 != 0) continue;
        string r = roda(p + "\n");
        r.pop_back();
        if (com_primo.count(p)) assert(primo(stoi(r)) && padrao(r) == p);
        else assert(r == "-1");
    }
    // Do texto: só 33 padrões não têm resposta.
    assert(todos.size() - com_primo.size() == 33);
    assert(roda("byebye\n") == "-1\n");
    assert(roda("motor\n") == "10607\n");
}
