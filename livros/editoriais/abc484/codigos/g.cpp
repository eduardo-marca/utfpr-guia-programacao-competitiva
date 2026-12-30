#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main() {
    string s, x, y;
    cin >> s >> x >> y;
    const int n = x.size(), m = y.size();

    // Bit a (0 <= a < n): dentro de um X, com a caracteres já lidos.
    // Bit n + b (0 <= b < m): dentro de um Y, com b caracteres já lidos.
    // Bit 0 ligado: o texto lido até aqui termina no fim de um bloco.
    int aceita[2] = {0, 0};  // aceita[c]: situações que podem ler c
    for (int c = 0; c < 2; c++) {
        for (int a = 0; a < n; a++)
            if (x[a] == '?' || x[a] == '0' + c) aceita[c] |= 1 << a;
        for (int b = 0; b < m; b++)
            if (y[b] == '?' || y[b] == '0' + c) aceita[c] |= 1 << (n + b);
    }
    const int fim_x = 1 << (n - 1), fim_y = 1 << (n + m - 1);
    const int inicio_x = 1, inicio_y = 1 << n;

    // Conjunto de situações possíveis depois de ler o caractere c.
    auto avanca = [&](int conj, int c) {
        conj &= aceita[c];
        int novo = (conj & ~fim_x & ~fim_y) << 1;
        if (conj & fim_x) novo |= inicio_x | inicio_y;
        if (conj & fim_y) novo |= inicio_x;  // depois de Y, só X
        return novo;
    };

    // dp[conj]: textos do prefixo lido que levam a esse conjunto.
    const int total = 1 << (n + m);
    vector<int> dp(total, 0), novo(total);
    dp[inicio_x | inicio_y] = 1;
    for (char ch : s) {
        fill(novo.begin(), novo.end(), 0);
        for (int conj = 1; conj < total; conj++) {  // o vazio não serve mais
            if (dp[conj] == 0) continue;
            for (int c = 0; c < 2; c++) {
                if (ch != '?' && ch != '0' + c) continue;
                int prox = avanca(conj, c);
                novo[prox] = (novo[prox] + dp[conj]) % MOD;
            }
        }
        swap(dp, novo);
    }

    int resposta = 0;
    for (int conj = 0; conj < total; conj++)
        if (conj & inicio_x) resposta = (resposta + dp[conj]) % MOD;
    cout << resposta << '\n';
}
