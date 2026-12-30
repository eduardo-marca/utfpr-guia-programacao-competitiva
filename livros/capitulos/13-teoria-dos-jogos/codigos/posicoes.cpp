// Jogo de subtração: há n palitos; cada jogador retira k palitos, com k
// em "jogadas"; quem não consegue jogar perde. vence[x] = true se a
// posição com x palitos é N (o jogador da vez vence). O(n * |jogadas|).
vector<bool> posicoes(int n, const vi& jogadas) {
    vector<bool> vence(n + 1, false);           // vence[0] = false (posição P)
    for (int x = 1; x <= n; x++)
        for (int k : jogadas)
            if (k <= x && !vence[x - k]) { vence[x] = true; break; }
    return vence;
}
