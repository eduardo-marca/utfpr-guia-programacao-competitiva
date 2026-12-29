#include <bits/stdc++.h>
using namespace std;

const int M = 100;  // maior coordenada
int g[M + 1][M + 1];

// Quem deixa uma bolinha aqui perde: o outro a leva a (0, 0)
bool ruim(int l, int c) { return l == 0 || c == 0 || l == c; }

int main() {
    for (int l = 1; l <= M; l++)
        for (int c = 1; c <= M; c++) {
            if (ruim(l, c)) continue;
            vector<bool> visto(3 * M + 2, false);
            auto olha = [&](int a, int b) {
                if (!ruim(a, b)) visto[g[a][b]] = true;
            };
            for (int u = 1; u <= l; u++) olha(l - u, c);
            for (int u = 1; u <= c; u++) olha(l, c - u);
            for (int u = 1; u <= min(l, c); u++) olha(l - u, c - u);
            while (visto[g[l][c]]) g[l][c]++;  // mex
        }

    int n, x = 0;
    bool imediata = false;  // alguma bolinha já vai a (0, 0)?
    cin >> n;
    while (n--) {
        int l, c;
        cin >> l >> c;
        if (ruim(l, c)) imediata = true;
        else x ^= g[l][c];
    }
    cout << (imediata || x != 0 ? 'Y' : 'N') << '\n';
}
