// Codeforces 895C (Square Subsets): subconjuntos não vazios cujo produto
// é quadrado perfeito, mod 1e9+7. Cada a_i <= 70 vira um vetor de 19
// bits (paridade dos expoentes dos primos até 67); o produto é quadrado
// se o XOR dos vetores é 0. Resposta: 2^(n - posto) - 1. O(19 n).
// Cole aqui a base XOR da apostila (base-xor.cpp):
#include "capitulos/12-matrizes-e-polinomios/codigos/base-xor.cpp"

int main() {
    const ll MOD = 1000000007;
    const vi primos = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43,
                       47, 53, 59, 61, 67};
    int n;
    cin >> n;
    BaseXor b;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        ll mask = 0;
        for (int j = 0; j < sz(primos); j++)
            while (x % primos[j] == 0) x /= primos[j], mask ^= 1LL << j;
        b.insere(mask);
    }
    ll r = 1;
    for (int i = 0; i < n - b.tam; i++) r = r * 2 % MOD;
    cout << (r - 1 + MOD) % MOD << '\n';
}
