// Red-Blue Hackenbush em talos (caminhos que saem do chão), dados de baixo
// para cima como strings de 'B' (azul, só Left apaga) e 'R' (vermelho, só
// Right apaga). O valor de um talo: cada aresta até a primeira troca de
// cor vale +1 (B) ou -1 (R); as seguintes valem +-1/2, +-1/4, ...
// A soma dos talos decide: > 0 Left vence, < 0 Right vence, = 0 quem joga
// perde. Valores vezes 2^100: exato se, em cada talo, até 100 arestas vêm
// depois da primeira troca de cor.
using i128 = __int128;
i128 valor_talo(const string& s) {
    const int K = 100;
    i128 v = 0;
    int i = 0;
    while (i < sz(s) && s[i] == s[0])
        v += (i128)(s[i] == 'B' ? 1 : -1) << K, i++;
    for (int d = 1; i < sz(s); i++, d++)
        v += (i128)(s[i] == 'B' ? 1 : -1) << (K - d);
    return v;
}
