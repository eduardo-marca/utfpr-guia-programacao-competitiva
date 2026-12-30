// Compara com a versão literal do enunciado (procura o menor i livre a
// partir de 1, toda vez) e mostra o erro da versão com só um contador.
#include "scripts/teste_solucao.hpp"
#include "cf-4c.cpp"
#undef main

string literal(const vector<string>& pedidos) {
    set<string> banco;
    string out;
    for (auto& s : pedidos) {
        if (!banco.count(s)) { banco.insert(s), out += "OK\n"; continue; }
        int i = 1;
        while (banco.count(s + to_string(i))) i++;
        banco.insert(s + to_string(i));
        out += s + to_string(i) + "\n";
    }
    return out;
}

string so_contador(const vector<string>& pedidos) {  // a versão errada
    map<string, int> c;
    string out;
    for (auto& s : pedidos) {
        int& k = c[s];
        out += (k == 0 ? string("OK") : s + to_string(k)) + "\n";
        k++;
    }
    return out;
}

int main() {
    // exemplo do texto
    vector<string> ex = {"ana", "bia", "ana", "ana", "bia", "ana1", "ana1"};
    assert(literal(ex) == "OK\nOK\nana1\nana2\nbia1\nana11\nana12\n");
    assert(so_contador(ex) == "OK\nOK\nana1\nana2\nbia1\nOK\nana11\n");
    assert(roda("7\nana\nbia\nana\nana\nbia\nana1\nana1\n") == literal(ex));
    mt19937 rng(4);
    vector<string> nomes = {"a", "b", "a1", "a2", "b1", "a11", "a1a", "a12"};
    for (int t = 0; t < 5000; t++) {
        int n = rng() % 12 + 1;
        vector<string> ped(n);
        string in = to_string(n) + "\n";
        for (auto& s : ped) s = nomes[rng() % sz(nomes)], in += s + "\n";
        assert(roda(in) == literal(ped));
    }
}
