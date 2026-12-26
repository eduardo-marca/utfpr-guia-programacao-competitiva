// Chomp por força bruta, para tabuleiros pequenos (até ~10 x 10). O estado
// é a altura de cada coluna (não crescente da esquerda para a direita).
// Comer a casa (linha i, coluna j) corta em i todas as colunas >= j. A
// casa (0, 0), no canto inferior esquerdo, é envenenada: quem a come
// perde, então ela nunca é jogada. Estados: C(linhas + colunas, colunas).
map<vi, pii> memo_chomp;
// Jogada vencedora {i, j}, ou {-1, -1} se quem joga perde.
pii chomp(const vi& h) {
    auto it = memo_chomp.find(h);
    if (it != memo_chomp.end()) return it->second;
    pii r = {-1, -1};
    for (int j = 0; j < sz(h) && r.first == -1; j++)
        for (int i = (j == 0); i < h[j] && r.first == -1; i++) {
            vi g = h;
            for (int c = j; c < sz(g); c++) g[c] = min(g[c], i);
            if (chomp(g).first == -1) r = {i, j};
        }
    return memo_chomp[h] = r;
}
