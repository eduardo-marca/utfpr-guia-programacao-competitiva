// Maior subsequência estritamente crescente (LIS).

// (1) O(n^2): dp[i] = tamanho da maior que TERMINA em i.
int lis_quadratica(const vll& a) {
    int n = sz(a), best = 0;
    vi dp(n, 1);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++)
            if (a[j] < a[i]) dp[i] = max(dp[i], dp[j] + 1);
        best = max(best, dp[i]);
    }
    return best;
}

// (2) O(n log n), devolvendo os ÍNDICES de uma LIS.
//     fim[k] = menor valor final possível de uma subsequência crescente
//     de tamanho k + 1; fim é sempre crescente, então usamos busca binária.
//     Para não decrescente, troque lower_bound por upper_bound.
vi lis(const vll& a) {
    vll fim;
    vi idx_fim, ant(sz(a), -1);       // ant: índice anterior na subsequência
    for (int i = 0; i < sz(a); i++) {
        int k = lower_bound(all(fim), a[i]) - fim.begin();
        if (k == sz(fim)) fim.push_back(a[i]), idx_fim.push_back(i);
        else fim[k] = a[i], idx_fim[k] = i;
        if (k > 0) ant[i] = idx_fim[k - 1];
    }
    vi res;
    for (int i = idx_fim.empty() ? -1 : idx_fim.back(); i != -1; i = ant[i])
        res.push_back(i);
    reverse(all(res));
    return res;
}
