#include <bits/stdc++.h>
using namespace std;

// posto[i]: quantas pessoas estão à esquerda da pessoa i.
vector<int> calcula_postos(const vector<int>& pos) {
    int n = pos.size();
    vector<int> ordem(n), posto(n);
    iota(ordem.begin(), ordem.end(), 0);
    sort(ordem.begin(), ordem.end(),
         [&](int i, int j) { return pos[i] < pos[j]; });
    for (int k = 0; k < n; k++) posto[ordem[k]] = k;
    return posto;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> s(n), t(n);
    for (int& v : s) cin >> v;
    for (int& v : t) cin >> v;
    vector<int> posto_s = calcula_postos(s), posto_t = calcula_postos(t);

    long long resposta = 0;

    // Pessoa com buraco: buracos à esquerda no começo e no fim.
    for (int i = 0; i < n; i++)
        resposta += abs((s[i] - posto_s[i]) - (t[i] - posto_t[i]));

    // Pessoa com pessoa: inversões. fila[k] é o posto final de quem começa
    // na k-ésima posição da esquerda para a direita.
    vector<int> fila(n);
    for (int i = 0; i < n; i++) fila[posto_s[i]] = posto_t[i];
    vector<int> bit(n + 1, 0);  // Fenwick: postos finais já vistos
    for (int k = 0; k < n; k++) {
        int menores = 0;  // já vistos com posto final menor que fila[k]
        for (int p = fila[k]; p > 0; p -= p & -p) menores += bit[p];
        resposta += k - menores;  // os outros já vistos são inversões
        for (int p = fila[k] + 1; p <= n; p += p & -p) bit[p]++;
    }
    cout << resposta << '\n';
}
