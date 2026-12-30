// Codeforces 1295D (Same GCDs): quantos 0 <= x < m têm
// mdc(a + x, m) = mdc(a, m) = g. Com y = a + x, y percorre m valores
// seguidos, que módulo m são todos os restos; mdc(y, m) = g equivale a
// y = g z com mdc(z, m/g) = 1: a resposta é phi(m / g). O(sqrt m).
// Cole aqui a phi de Euler da apostila (phi.cpp):
#include "capitulos/10-teoria-dos-numeros/codigos/phi.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        ll a, m;
        cin >> a >> m;
        cout << phi(m / gcd(a, m)) << '\n';
    }
}
