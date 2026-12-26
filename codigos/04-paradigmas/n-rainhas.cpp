// N rainhas: quantas formas de colocar n rainhas num tabuleiro n x n sem
// que duas se ataquem. Backtracking linha a linha, com poda. O(n!) no pior
// caso, bem menos na prática (n = 13 em uma fração de segundo).
struct NRainhas {
    int n, total = 0;
    vector<bool> col, diag1, diag2;  // colunas e diagonais já ocupadas
    NRainhas(int n) : n(n), col(n), diag1(2 * n - 1), diag2(2 * n - 1) {}

    void resolver(int lin) {
        if (lin == n) {
            total++;                 // todas as linhas têm uma rainha
            return;
        }
        for (int c = 0; c < n; c++) {
            // diagonal "\" tem lin - c constante; "/" tem lin + c constante
            int d1 = lin - c + n - 1, d2 = lin + c;
            if (col[c] || diag1[d1] || diag2[d2]) continue;  // poda
            col[c] = diag1[d1] = diag2[d2] = true;
            resolver(lin + 1);
            col[c] = diag1[d1] = diag2[d2] = false;          // retrocede
        }
    }
};
