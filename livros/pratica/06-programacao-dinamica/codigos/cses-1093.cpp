// CSES 1093 (Two Sets II): de quantas formas 1..n se divide em dois
// conjuntos de mesma soma (módulo 1e9+7). O número n fica sempre no
// segundo conjunto, para não contar cada divisão duas vezes.
// O(n S) tempo e O(S) memória, com S = n(n+1)/4 (até ~63 mil).
const ll MOD = 1e9 + 7;

int main() {
    int n;
    cin >> n;
    int total = n * (n + 1) / 2, alvo = total / 2;
    // cnt[s]: subconjuntos de {1, ..., i} com soma s (mochila 0/1)
    vll cnt(alvo + 1, 0);
    cnt[0] = 1;
    for (int i = 1; i < n; i++)         // sem o n
        for (int s = alvo; s >= i; s--)  // de trás para frente: 0/1
            cnt[s] = (cnt[s] + cnt[s - i]) % MOD;
    cout << (total % 2 == 1 ? 0 : cnt[alvo]) << '\n';
}
