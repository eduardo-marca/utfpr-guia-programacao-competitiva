#include <bits/stdc++.h>
using namespace std;

int main() {
    int w;
    string s, t;
    cin >> w >> s >> t;

    // Máximo de broches até a coluna atual, conforme o que há nela:
    // nada, um broche em cima ou um broche embaixo.
    const int IMPOSSIVEL = -1000000000;
    int nada = 0, cima = IMPOSSIVEL, baixo = IMPOSSIVEL;

    for (int j = 0; j < w; j++) {
        int novo_nada = max({nada, cima, baixo});
        int novo_cima = IMPOSSIVEL, novo_baixo = IMPOSSIVEL;
        if (s[j] == '.') novo_cima = max(nada, baixo) + 1;
        if (t[j] == '.') novo_baixo = max(nada, cima) + 1;
        nada = novo_nada;
        cima = novo_cima;
        baixo = novo_baixo;
    }
    cout << max({nada, cima, baixo}) << '\n';
}
