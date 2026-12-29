#include <bits/stdc++.h>
using namespace std;

string casa[8];
bool coluna[8], soma[15], diferenca[15];  // o que já está atacado

// Quantas maneiras há de completar as linhas l, l + 1, ..., 7.
int coloca(int l) {
    if (l == 8) return 1;
    int maneiras = 0;
    for (int c = 0; c < 8; c++) {
        int s = l + c, d = l - c + 7;  // as duas diagonais da casa
        if (casa[l][c] == '*' || coluna[c] || soma[s] || diferenca[d])
            continue;
        coluna[c] = soma[s] = diferenca[d] = true;
        maneiras += coloca(l + 1);
        coluna[c] = soma[s] = diferenca[d] = false;  // tira a rainha
    }
    return maneiras;
}

int main() {
    for (string& linha : casa) cin >> linha;
    cout << coloca(0) << '\n';
}
