// CSES 2185 (Prime Multiples): quantos x em [1, n] são divisíveis por
// pelo menos um de k <= 20 primos. Inclusão-exclusão sobre os 2^k
// subconjuntos, com cuidado com o estouro do produto. O(2^k k).
// Cole aqui a inclusão-exclusão da apostila (inclusao-exclusao.cpp):
#include "capitulos/11-combinatoria-e-probabilidade/codigos/inclusao-exclusao.cpp"

int main() {
    ll n;
    int k;
    cin >> n >> k;
    vll a(k);
    for (ll& x : a) cin >> x;
    cout << divisiveis_por_algum(n, a) << '\n';
}
