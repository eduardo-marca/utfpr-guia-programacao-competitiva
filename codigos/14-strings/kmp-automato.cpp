// Autômato KMP sobre o alfabeto 'a'..'z': aut[k][c] = quantos caracteres
// de p ficam casados depois de ler c tendo k casados (0 <= k <= |p|).
// O(26 |p|). Útil em DP do tipo "strings de tamanho n sem conter p".
vector<array<int, 26>> automato_kmp(const string& p) {
    int m = sz(p);
    vi pi(m, 0);
    for (int i = 1; i < m; i++) {           // função de prefixo de p
        int k = pi[i - 1];
        while (k > 0 && p[i] != p[k]) k = pi[k - 1];
        pi[i] = k + (p[i] == p[k]);
    }
    vector<array<int, 26>> aut(m + 1);
    for (int k = 0; k <= m; k++)
        for (int c = 0; c < 26; c++) {
            if (k < m && p[k] - 'a' == c) aut[k][c] = k + 1;
            else aut[k][c] = k == 0 ? 0 : aut[pi[k - 1]][c];
        }
    return aut;
}
