// Problemas de troco com moedas ilimitadas, valores c[i] >= 1.
// Todos em O(n * x), com n moedas e valor x.

// (1) Menor número de moedas para pagar x, com reconstrução.
//     Devolve as moedas usadas, ou {-1} se for impossível.
vi menor_troco(const vi& c, int x) {
    const int INF = INT_MAX / 2;
    vi dp(x + 1, INF), ult(x + 1, -1);  // ult[v]: última moeda usada em v
    dp[0] = 0;
    for (int v = 1; v <= x; v++)
        for (int m : c)
            if (m <= v && dp[v - m] + 1 < dp[v]) dp[v] = dp[v - m] + 1, ult[v] = m;
    if (dp[x] >= INF) return {-1};
    vi moedas;
    for (int v = x; v > 0; v -= ult[v]) moedas.push_back(ult[v]);
    return moedas;
}

// (2) Quantas SEQUÊNCIAS de moedas somam x (a ordem importa).
ll sequencias(const vi& c, int x, ll mod) {
    vll dp(x + 1, 0);
    dp[0] = 1;
    for (int v = 1; v <= x; v++)          // para cada valor...
        for (int m : c)                   // ...a última moeda pode ser m
            if (m <= v) dp[v] = (dp[v] + dp[v - m]) % mod;
    return dp[x];
}

// (3) Quantos MULTICONJUNTOS de moedas somam x (a ordem não importa):
//     processa uma moeda de cada vez, no laço externo.
ll combinacoes(const vi& c, int x, ll mod) {
    vll dp(x + 1, 0);
    dp[0] = 1;
    for (int m : c)
        for (int v = m; v <= x; v++) dp[v] = (dp[v] + dp[v - m]) % mod;
    return dp[x];
}
