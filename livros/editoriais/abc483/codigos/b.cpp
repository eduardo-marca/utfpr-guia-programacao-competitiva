#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    cin >> n >> q;

    // Pilha do topo para a base; o sinal guarda o lado da carta.
    vector<int> pilha(n);
    for (int i = 0; i < n; i++) pilha[i] = i + 1;

    while (q--) {
        int k;
        cin >> k;
        reverse(pilha.begin(), pilha.begin() + k);     // inverte a ordem
        for (int i = 0; i < k; i++) pilha[i] = -pilha[i];  // e vira cada uma
    }
    for (int x : pilha) cout << x << '\n';
}
