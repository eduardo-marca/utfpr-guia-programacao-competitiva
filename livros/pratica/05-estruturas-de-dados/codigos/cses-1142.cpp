// CSES 1142 (Advertisement): maior retângulo encostado numa cerca de
// tábuas de largura 1 e alturas k_i. Pilha monotônica, O(n).
// Cole aqui a pilha monotônica da apostila (monotonica.cpp):
#include "capitulos/05-estruturas-de-dados/codigos/monotonica.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vll k(n);
    for (ll& x : k) cin >> x;
    cout << maior_retangulo(k) << '\n';   // até 2e5 * 1e9: long long
}
