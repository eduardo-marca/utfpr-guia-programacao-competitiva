// CSES 2163 (Josephus Problem II): n crianças em círculo; pulam-se k e a
// seguinte sai. Ordem de saída. ordered_set: a próxima a sair está na
// posição (atual + k) mod (quantas restam). O(n log n).
// Cole aqui o ordered_set da apostila (Cap. 2).
#include "capitulos/02-cpp-e-stl/codigos/ordered-set.cpp"

int main() {
    int n;
    ll k;
    cin >> n >> k;
    ordered_set<int> circulo;
    for (int i = 1; i <= n; i++) circulo.insert(i);
    ll pos = 0;  // índice, entre as que restam, de onde a contagem começa
    for (int r = n; r >= 1; r--) {
        pos = (pos + k) % r;
        auto it = circulo.find_by_order(pos);
        cout << *it << (r > 1 ? ' ' : '\n');
        circulo.erase(it);  // a seguinte passa a ocupar o índice pos
    }
}
