// Problema D: a existência contra a busca em todos os pesos pequenos, e a
// resposta conferida com aritmética de 128 bits.
#include "scripts/teste_solucao.hpp"
#include "../codigos/d.cpp"
#undef main

// Confere a saída e devolve se ela é Yes.
bool confere(const vector<int>& a, const vector<int>& b) {
    const int n = a.size();
    string e = to_string(n) + "\n";
    for (int x : a) e += to_string(x) + " ";
    e += "\n";
    for (int x : b) e += to_string(x) + " ";
    istringstream saida(roda(e + "\n"));
    string r;
    saida >> r;
    if (r == "No") return false;
    assert(r == "Yes");
    __int128 dif = 0;
    for (int i = 0; i < n; i++) {
        long long w;
        assert(saida >> w);
        assert(1 <= w && w <= 1000000000000000000LL);
        dif += (__int128)w * (a[i] - b[i]);
    }
    assert(dif > 0);
    return true;
}

int main() {
    assert(confere({4, 7, 4}, {5, 5, 5}));
    assert(!confere({3, 3, 3}, {4, 7, 4}));
    assert(!confere({2}, {2}));

    // N <= 3 e quantidades até 4: se há resposta, há uma com pesos até 7,
    // porque os outros tipos tiram no máximo 2 * 3 = 6.
    mt19937 rng(1);
    for (int caso = 0; caso < 20000; caso++) {
        const int n = 1 + rng() % 3;
        vector<int> a(n), b(n);
        for (int& x : a) x = 1 + rng() % 4;
        for (int& x : b) x = 1 + rng() % 4;
        bool existe = false;
        for (int w = 0; w < 343; w++) {
            int dif = 0;
            for (int i = 0, r = w; i < n; i++, r /= 7)
                dif += (r % 7 + 1) * (a[i] - b[i]);
            existe |= dif > 0;
        }
        assert(confere(a, b) == existe);
    }

    // Pior caso: uma pedra a mais num tipo, 10^9 - 1 a menos nos outros.
    const int n = 100000;
    vector<int> a(n, 1), b(n, 1000000000);
    assert(!confere(a, b));
    a[n / 2] = 2;
    b[n / 2] = 1;
    assert(confere(a, b));
}
