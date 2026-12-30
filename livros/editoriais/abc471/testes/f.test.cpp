// Problema F: contra todas as escolhas e ordens, e casos com N máximo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/f.cpp"
#undef main

string resolve(int k, const vector<string>& s) {
    string e = to_string(s.size()) + " " + to_string(k) + "\n";
    for (auto& x : s) e += x + "\n";
    return roda(e);
}

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 6000; caso++) {
        const int n = 1 + rng() % 6, k = 1 + rng() % n;
        const string dig = caso % 3 == 0 ? "01" : caso % 3 == 1 ? "0012" : "0129";
        vector<string> s(n);
        for (auto& x : s) {
            x.resize(1 + rng() % 4);
            for (char& c : x) c = dig[rng() % dig.size()];
            if (rng() % 2) x[0] = '0';
        }
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        string melhor = "0";
        do {
            string t;
            for (int i = 0; i < k; i++) t += s[p[i]];
            while (t.size() > 1 && t[0] == '0') t.erase(0, 1);
            if (make_pair(t.size(), t) > make_pair(melhor.size(), melhor))
                melhor = t;
        } while (next_permutation(p.begin(), p.end()));
        assert(resolve(k, s) == melhor + "\n");
    }

    // Exemplos do texto.
    assert(resolve(1, {"0001", "5"}) == "5\n");
    assert(resolve(2, {"9", "8", "07"}) == "907\n");
    assert(resolve(2, {"012", "034", "5"}) == "34012\n");
    assert(resolve(2, {"0045", "003", "12", "7"}) == "120045\n");
    assert(resolve(2, {"0045", "003"}) == "45003\n");
    assert(resolve(2, {"0045", "7"}) == "70045\n");
    assert(resolve(2, {"9", "95"}) == "995\n");

    // N máximo: tudo igual; e tamanhos e zeros variados, que forçam muitos
    // candidatos a última string.
    const int n = 100000;
    string noves(10 * n, '9');
    assert(resolve(n, vector<string>(n, "9999999999")) == noves + "\n");
    vector<string> s(n);
    for (int i = 0; i < n; i++) {
        const int zeros = i < n / 2 ? 9 : rng() % 10;
        s[i] = string(zeros, '0') + string(1 + rng() % (10 - zeros), '7');
    }
    assert(resolve(n / 2, s)[0] == '7');
}
