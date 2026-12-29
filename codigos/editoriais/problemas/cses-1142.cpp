#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> altura(n + 2, 0);  // tábuas de altura 0 nas duas pontas
    for (int i = 1; i <= n; i++) cin >> altura[i];

    long long melhor = 0;
    vector<int> pilha = {0};  // posições; as alturas crescem até o topo
    for (int i = 1; i <= n + 1; i++) {
        // A tábua i é mais baixa que a do topo: o cartaz com a altura do
        // topo termina em i - 1.
        while (altura[pilha.back()] > altura[i]) {
            long long h = altura[pilha.back()];
            pilha.pop_back();
            int esquerda = pilha.back();  // primeira que não cabe à esquerda
            melhor = max(melhor, h * (i - esquerda - 1));
        }
        pilha.push_back(i);
    }
    cout << melhor << '\n';
}
