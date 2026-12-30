// Compara com uma força bruta (emparelhamento máximo por todas as
// atribuições) em entradas aleatórias pequenas.
#include "scripts/teste_solucao.hpp"
#include "cses-1084.cpp"
#undef main

int n, m;
ll k;
vll a, b;
vector<bool> usado;

int bruta(int i) {  // melhor resultado para os candidatos i..n-1
    if (i == n) return 0;
    int melhor = bruta(i + 1);  // o candidato i fica sem apartamento
    for (int j = 0; j < m; j++)
        if (!usado[j] && abs(a[i] - b[j]) <= k) {
            usado[j] = true;
            melhor = max(melhor, 1 + bruta(i + 1));
            usado[j] = false;
        }
    return melhor;
}

// a ideia errada do texto: na ordem da entrada, cada candidato pega o
// apartamento livre mais próximo do tamanho que ele quer
int mais_proximo(vll a, vll b, ll k) {
    int cnt = 0;
    for (ll x : a) {
        int melhor = -1;
        for (int j = 0; j < sz(b); j++)
            if (abs(b[j] - x) <= k &&
                (melhor < 0 || abs(b[j] - x) < abs(b[melhor] - x)))
                melhor = j;
        if (melhor >= 0) cnt++, b.erase(b.begin() + melhor);
    }
    return cnt;
}

int main() {
    // contraexemplo do texto: k = 1, a = [2, 1], b = [2, 3]
    n = 2, m = 2, k = 1, a = {2, 1}, b = {2, 3}, usado.assign(2, false);
    assert(mais_proximo(a, b, k) == 1 && bruta(0) == 2);
    assert(roda("2 2 1\n2 1\n2 3\n") == "2\n");
    assert(roda("5 4 3\n10 2 20 15 7\n9 1 18 30\n") == "3\n");
    mt19937 rng(1084);
    for (int t = 0; t < 3000; t++) {
        n = rng() % 6 + 1, m = rng() % 6 + 1, k = rng() % 4;
        a.assign(n, 0), b.assign(m, 0), usado.assign(m, false);
        string in = to_string(n) + " " + to_string(m) + " " + to_string(k) + "\n";
        for (ll& x : a) x = rng() % 15 + 1, in += to_string(x) + " ";
        in += "\n";
        for (ll& x : b) x = rng() % 15 + 1, in += to_string(x) + " ";
        in += "\n";
        assert(roda(in) == to_string(bruta(0)) + "\n");
    }
}
