#include "sudoku.cpp"
bool valido(int g[9][9]) {
    for (int i = 0; i < 9; i++) {
        int l = 0, c = 0, q = 0;
        for (int j = 0; j < 9; j++) {
            l |= 1 << g[i][j], c |= 1 << g[j][i];
            q |= 1 << g[i / 3 * 3 + j / 3][i % 3 * 3 + j % 3];
        }
        if (l != 0x3FE || c != 0x3FE || q != 0x3FE) return false;
    }
    return true;
}
int main() {
    const char* jogos[] = {
        "530070000600195000098000060800060003400803001700020006060000280000419005000080079",
        "800000000003600000070090200050007000000045700000100030001000068008500010090000400",
        "000000000000003085001020000000507000004000100090000000500000073002010000000040009",
    };
    for (auto s : jogos) {
        Sudoku su;
        for (int k = 0; k < 81; k++) su.g[k / 9][k % 9] = s[k] - '0';
        assert(su.iniciar() && su.resolver() && valido(su.g));
        for (int k = 0; k < 81; k++)
            if (s[k] != '0') assert(su.g[k / 9][k % 9] == s[k] - '0');
    }
    Sudoku ruim;
    memset(ruim.g, 0, sizeof ruim.g);
    ruim.g[0][0] = ruim.g[0][5] = 7;   // dois 7 na mesma linha
    assert(!ruim.iniciar());
}
