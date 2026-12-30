// CSES 1730 (Nim Game I): Nim clássico. O jogador da vez vence se e só
// se o XOR das pilhas é diferente de zero. O(n) por caso.
// Cole aqui o Nim da apostila (nim.cpp):
#include "capitulos/13-teoria-dos-jogos/codigos/nim.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vll a(n);
        for (ll& x : a) cin >> x;
        cout << (vence_nim(a) ? "first" : "second") << '\n';
    }
}
