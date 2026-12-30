// Resolve um sudoku 9 x 9 por backtracking. g[i][j] em 0..9 (0 = vazio).
// Devolve true e preenche g se houver solução.
// Poda: em cada passo, escolhe a célula vazia com MENOS candidatos.
struct Sudoku {
    int g[9][9];
    int lin[9] = {}, col[9] = {}, bloco[9] = {};  // máscaras dos dígitos usados

    static int b(int i, int j) { return i / 3 * 3 + j / 3; }
    void marca(int i, int j, int d) {   // liga/desliga o dígito d (XOR)
        lin[i] ^= 1 << d, col[j] ^= 1 << d, bloco[b(i, j)] ^= 1 << d;
    }
    bool iniciar() {                    // false se a entrada já é inválida
        for (int i = 0; i < 9; i++)
            for (int j = 0; j < 9; j++)
                if (int d = g[i][j]) {
                    if ((lin[i] | col[j] | bloco[b(i, j)]) >> d & 1)
                        return false;
                    marca(i, j, d);
                }
        return true;
    }
    bool resolver() {
        int bi = -1, bj = -1, bcand = 0, menor = 10;
        for (int i = 0; i < 9; i++)
            for (int j = 0; j < 9; j++) {
                if (g[i][j]) continue;
                int cand = ~(lin[i] | col[j] | bloco[b(i, j)]) & 0x3FE;
                int c = __builtin_popcount(cand);
                if (c < menor) menor = c, bi = i, bj = j, bcand = cand;
            }
        if (bi == -1) return true;      // não há célula vazia: resolvido
        for (int d = 1; d <= 9; d++) {
            if (!(bcand >> d & 1)) continue;
            g[bi][bj] = d, marca(bi, bj, d);
            if (resolver()) return true;
            g[bi][bj] = 0, marca(bi, bj, d);  // retrocede
        }
        return false;                   // nenhum dígito serve
    }
};
