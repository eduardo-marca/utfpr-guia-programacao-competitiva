// AtCoder Library Practice C (Floor Sum): soma de floor((a i + b) / m)
// para i de 0 a n - 1, em cada um dos T casos. O(log m) por caso.
// Cole aqui a soma de pisos da apostila (soma-pisos.cpp):
#include "capitulos/10-teoria-dos-numeros/codigos/soma-pisos.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        ll n, m, a, b;
        cin >> n >> m >> a >> b;
        cout << soma_pisos(n, m, a, b) << '\n';
    }
}
