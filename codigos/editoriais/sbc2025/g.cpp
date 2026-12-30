#include <bits/stdc++.h>
using namespace std;
#define all(x) (x).begin(), (x).end()

// SBC 2025 G (Generating patterns): padrão de 8 bits que gera c com
// menos operações XOR. Para cada padrão, testa as operações que começam
// antes da string; as outras são forçadas. O(4^7 * 4/3 * n).
int main() {
    int n, melhor = INT_MAX, padrao = 0;
    string c;
    cin >> n >> c;
    vector<unsigned char> alvo(n);
    for (int i = 0; i < n; i++) alvo[i] = c[i] - '0';
    if (count(all(alvo), 1) == 0) melhor = 0;      // padrão 00000000
    for (int b = 1; b < 256 && melhor > 0; b++) {
        // b7 é o bit 0 de b, e o bit i de x diz se houve uma operação
        // i posições antes da mais recente que alcança a célula
        int f = __builtin_clz(b) - 24;     // zeros à esquerda do padrão
        int resto = b & ((1 << (7 - f)) - 1);      // depois do 1º bit 1
        vector<unsigned char> par(128);
        for (int x = 0; x < 128; x++) {    // efeito das 7 anteriores
            int r = 0;
            for (int i = 1; i < 8 - f; i++)
                r ^= (x >> (i - 1)) & (resto >> (7 - f - i));
            par[x] = r & 1;
        }
        for (int ini = 0; ini < 1 << (7 - f); ini++) {
            int x = ini, q = __builtin_popcount(ini);
            for (int i = 0; i < n && q < melhor; i++) {
                int op = par[x] ^ alvo[i];
                q += op;
                x = (2 * x + op) & 127;
            }
            if (q < melhor) melhor = q, padrao = b;
        }
    }
    cout << bitset<8>(padrao) << ' ' << melhor << '\n';
}
