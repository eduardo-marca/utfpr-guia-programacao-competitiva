// Jogo nas pontas (CSES Removal Game): dois jogadores retiram, alternada-
// mente, o primeiro ou o último número da lista; cada um soma o que
// retira. dif[i][j] = (meus pontos - pontos do outro) jogando ótimo em
// a[i..j], sendo a minha vez. Devolve os pontos do primeiro. O(n^2).
ll jogo_pontas(const vll& a) {
    int n = sz(a);
    vector<vll> dif(n, vll(n, 0));
    for (int i = n - 1; i >= 0; i--) {
        dif[i][i] = a[i];
        for (int j = i + 1; j < n; j++)
            dif[i][j] = max(a[i] - dif[i + 1][j], a[j] - dif[i][j - 1]);
    }
    ll total = accumulate(all(a), 0LL);
    return (total + dif[0][n - 1]) / 2;
}
