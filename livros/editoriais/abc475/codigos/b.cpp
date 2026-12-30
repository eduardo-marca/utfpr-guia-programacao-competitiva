#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    int um = 0, dez = 0, cem = 0;
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        // Quanto falta para o próximo múltiplo de 1000 (0 se já é um).
        int troco = (1000 - a % 1000) % 1000;
        // Com poucas moedas, cada algarismo do troco é uma quantidade.
        cem += troco / 100;
        dez += troco / 10 % 10;
        um += troco % 10;
    }
    cout << um << ' ' << dez << ' ' << cem << '\n';
}
