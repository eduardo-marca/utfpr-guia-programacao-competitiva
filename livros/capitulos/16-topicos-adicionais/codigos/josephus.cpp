// Problema de Josephus: n pessoas em círculo (0..n-1); a partir da 0,
// conta-se k e a k-ésima sai; a contagem recomeça na seguinte.
// josephus(n, k): quem sobra, pela recorrência J(1) = 0,
//   J(m) = (J(m - 1) + k) mod m. O(n).
// josephus2(n): caso k = 2 em O(1), pela fórmula achada observando a
//   tabela: com n = 2^a + L (0 <= L < 2^a), sobra a pessoa 2L.
int josephus(int n, int k) {
    int j = 0;                            // J(1)
    for (int m = 2; m <= n; m++) j = (j + k) % m;
    return j;
}
ll josephus2(ll n) {
    ll L = n - (1LL << __lg(n));
    return 2 * L;
}
