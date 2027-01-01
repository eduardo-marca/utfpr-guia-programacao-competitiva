#include <bits/stdc++.h>
using namespace std;

// base[b]: um número cujo maior bit é b, ou 0 se não há.
int base[30];

// Devolve false se x já pode ser formado com a base.
bool insere(int x) {
    for (int b = 29; b >= 0; b--) {
        if (!(x >> b & 1)) continue;
        if (base[b] == 0) {
            base[b] = x;
            return true;
        }
        x ^= base[b];
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        insere(x);
    }
    int maior = 0;
    for (int b = 29; b >= 0; b--) {
        maior = max(maior, maior ^ base[b]);  // liga o bit b, se der
    }
    cout << maior << '\n';
}
