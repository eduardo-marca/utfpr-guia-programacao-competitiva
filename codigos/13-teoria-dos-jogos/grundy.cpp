// Números de Grundy (teorema de Sprague-Grundy).

// mex: menor inteiro >= 0 que não está em v. O(|v|).
int mex(const vi& v) {
    vector<bool> tem(sz(v) + 1, false);
    for (int x : v)
        if (x <= sz(v)) tem[x] = true;
    int m = 0;
    while (tem[m]) m++;
    return m;
}

// Grundy do jogo de subtração (retira k em "jogadas") para 0..n.
// O(n * |jogadas|).
vi grundy_subtracao(int n, const vi& jogadas) {
    vi g(n + 1, 0);
    for (int x = 1; x <= n; x++) {
        vi viz;
        for (int k : jogadas)
            if (k <= x) viz.push_back(g[x - k]);
        g[x] = mex(viz);
    }
    return g;
}

// Jogo de Grundy: uma jogada divide uma pilha em duas pilhas NÃO VAZIAS
// de tamanhos DIFERENTES. A posição resultante é a soma de dois jogos,
// cujo Grundy é o XOR dos dois. O(n^2).
vi grundy_divisao(int n) {
    vi g(n + 1, 0);
    for (int x = 1; x <= n; x++) {
        vi viz;
        for (int a = 1; 2 * a < x; a++) viz.push_back(g[a] ^ g[x - a]);
        g[x] = mex(viz);
    }
    return g;
}
