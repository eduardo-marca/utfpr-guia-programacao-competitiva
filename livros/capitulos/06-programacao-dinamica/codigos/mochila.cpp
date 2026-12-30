// Problemas da mochila. Itens com peso w[i] >= 1 e valor v[i];
// capacidade W. dp[c] = maior valor com peso total <= c.

// (1) Mochila 0/1 (cada item no máximo uma vez). O(n W), memória O(W).
//     A capacidade é percorrida de cima para baixo, para que dp[c - w]
//     ainda seja o valor SEM o item atual.
ll mochila01(const vi& w, const vll& v, int W) {
    vll dp(W + 1, 0);
    for (int i = 0; i < sz(w); i++)
        for (int c = W; c >= w[i]; c--) dp[c] = max(dp[c], dp[c - w[i]] + v[i]);
    return dp[W];
}

// (2) Mochila ilimitada (cada item quantas vezes quiser): de baixo para
//     cima, dp[c - w] já pode conter o item atual. O(n W).
ll mochila_ilimitada(const vi& w, const vll& v, int W) {
    vll dp(W + 1, 0);
    for (int i = 0; i < sz(w); i++)
        for (int c = w[i]; c <= W; c++) dp[c] = max(dp[c], dp[c - w[i]] + v[i]);
    return dp[W];
}

// (3) Mochila limitada (item i até q[i] vezes): divide q[i] em potências
//     de 2 (1, 2, 4, ..., resto) e resolve como 0/1. O(W * soma log q[i]).
ll mochila_limitada(const vi& w, const vll& v, const vi& q, int W) {
    vi w2;
    vll v2;
    for (int i = 0; i < sz(w); i++)
        for (int k = 1, resta = q[i]; resta > 0; k *= 2) {
            int u = min(k, resta);          // pacote com u cópias do item
            w2.push_back(u * w[i]), v2.push_back(u * v[i]);
            resta -= u;
        }
    return mochila01(w2, v2, W);
}

// (4) Soma de subconjuntos: quais somas <= MAXS são possíveis com os
//     valores de a (cada um no máximo uma vez)? O(n MAXS / 64) com bitset.
const int MAXS = 100000;
bitset<MAXS + 1> somas_possiveis(const vi& a) {
    bitset<MAXS + 1> pode;
    pode[0] = 1;
    for (int x : a) pode |= pode << x;      // com ou sem x
    return pode;
}
