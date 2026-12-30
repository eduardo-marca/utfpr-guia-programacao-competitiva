#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int h, w;
    cin >> h >> w;
    vector<string> g(h);
    for (string& linha : g) cin >> linha;

    // Transpõe, se for preciso, para ter h <= w.
    if (h > w) {
        vector<string> tr(w, string(h, '.'));
        for (int i = 0; i < h; i++)
            for (int j = 0; j < w; j++) tr[j][i] = g[i][j];
        g = tr;
        swap(h, w);
    }

    long long total = 1;  // a grade sem nenhuma mudança
    for (int cima = 0; cima < h; cima++) {
        // tem[c]: a coluna c tem casa branca entre as linhas cima e baixo.
        vector<char> tem(w, 0);
        for (int baixo = cima; baixo < h; baixo++) {
            int cont = 0;  // colunas com branca até c
            // Quantas opções de coluna esquerda deixam uma casa branca na
            // linha de cima (lim_cima) e na de baixo (lim_baixo).
            int lim_cima = 0, lim_baixo = 0;
            for (int c = 0; c < w; c++) {
                if (g[baixo][c] == '.') tem[c] = 1;
                cont += tem[c];
                if (g[cima][c] == '.') lim_cima = cont;
                if (g[baixo][c] == '.') lim_baixo = cont;
                if (tem[c]) total += min(lim_cima, lim_baixo);
            }
        }
    }
    cout << total << '\n';
}
