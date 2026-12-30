#include <bits/stdc++.h>
using namespace std;

// SBC 2026 L (Labirinto): cada diagonal é um bit, e os interruptores só
// deixam andar na ordem do código de Gray: 2^10 - 1 acionamentos, com um
// corredor comprido entre eles.
int main() {
    const int D = 10, W = 60, SERP = 2;            // SERP linhas de corredor
    int n = 2 * SERP + 4 * D + 1;
    vector<string> g(n, string(W, '#'));
    for (int i = 0; i < SERP; i++) {               // zigue-zague no topo
        int lin = 2 * i + 1;
        for (int c = 1; c < W - 1; c++) g[lin][c] = '.';
        g[lin + 1][i % 2 ? 2 : W - 2] = '.';       // desce para a próxima
    }
    g[1][1] = '*';
    g[1][2] = 'X';                                 // interruptor do bit 1
    for (int i = 0; i < D; i++) {                  // diagonal do bit i + 1
        int lin = 2 * SERP + 1 + 4 * i;
        g[lin][2] = '/';                           // bit 0: segue à esquerda
        g[lin][3] = i + 1 < D ? 'X' : 'F';         // bit 1: sala à direita
        if (i + 1 < D) {
            g[lin][1] = g[lin + 1][1] = g[lin + 2][1] = '.';
            g[lin + 2][2] = g[lin + 3][2] = '.';
        }
    }
    cout << n << ' ' << W << '\n';
    for (auto& s : g) cout << s << '\n';
}
