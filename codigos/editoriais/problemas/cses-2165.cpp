#include <bits/stdc++.h>
using namespace std;

vector<pair<int, int>> movimentos;

// Leva os n discos menores de origem para destino, usando a pilha auxiliar.
void move_torre(int n, int origem, int destino, int auxiliar) {
    if (n == 0) return;
    move_torre(n - 1, origem, auxiliar, destino);  // libera o disco n
    movimentos.push_back({origem, destino});       // move o disco n
    move_torre(n - 1, auxiliar, destino, origem);  // põe os outros em cima
}

int main() {
    int n;
    cin >> n;
    move_torre(n, 1, 3, 2);
    cout << movimentos.size() << '\n';
    for (auto [a, b] : movimentos) cout << a << ' ' << b << '\n';
}
