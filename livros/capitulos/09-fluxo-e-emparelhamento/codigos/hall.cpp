// Teorema de Hall com deficiência: o emparelhamento máximo deixa de fora
// max |S| - |N(S)| vértices da esquerda, com S em todos os subconjuntos.

// (1) Esquerda pequena (nl <= 20): viz[u] = máscara de vizinhos na
//     direita (até 64). Tamanho do emparelhamento máximo. O(2^nl).
int emparelhamento_hall(const vector<ll>& viz) {
    int nl = sz(viz), falta = 0;
    vll n(1 << nl, 0);                       // n[S] = N(S)
    for (int s = 1; s < (1 << nl); s++) {
        n[s] = n[s & (s - 1)] | viz[__builtin_ctz(s)];
        falta = max(falta, __builtin_popcount(s)
                               - __builtin_popcountll(n[s]));
    }
    return nl - falta;
}

// (2) Poucos TIPOS (T <= 20), muitas pessoas: qtd[t] itens do tipo t;
//     aceita[M] = pessoas que aceitam exatamente os tipos da máscara M.
//     Dá para dar um item aceito a cada pessoa? O(2^T T).
bool todos_atendidos(const vll& qtd, vll aceita) {
    int T = sz(qtd);
    // aceita[M] vira: pessoas cujos tipos estão todos DENTRO de M (SOS)
    for (int t = 0; t < T; t++)
        for (int m = 0; m < (1 << T); m++)
            if (m >> t & 1) aceita[m] += aceita[m ^ (1 << t)];
    vll itens(1 << T, 0);
    for (int m = 0; m < (1 << T); m++) {
        if (m) itens[m] = itens[m & (m - 1)] + qtd[__builtin_ctz(m)];
        if (aceita[m] > itens[m]) return false;    // gente demais para M
    }
    return true;
}
