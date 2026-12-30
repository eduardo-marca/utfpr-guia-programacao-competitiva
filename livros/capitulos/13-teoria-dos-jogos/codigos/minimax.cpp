// Minimax com poda alfa-beta no jogo da velha. O tabuleiro tem 9 casas
// ('.', 'X' ou 'O'). valor() devolve o resultado com jogo perfeito do
// ponto de vista de X: 1 (X vence), 0 (empate) ou -1 (O vence).
// [alfa, beta]: intervalo de valores que ainda interessam; fora dele, a
// busca daquele ramo pode parar.
int vencedor(const string& t) {                 // 1 = X, -1 = O, 0 = nada
    static const int L[8][3] = {{0,1,2},{3,4,5},{6,7,8},{0,3,6},
                                {1,4,7},{2,5,8},{0,4,8},{2,4,6}};
    for (auto& l : L)
        if (t[l[0]] != '.' && t[l[0]] == t[l[1]] && t[l[1]] == t[l[2]])
            return t[l[0]] == 'X' ? 1 : -1;
    return 0;
}

int alfabeta(string& t, bool vezX, int alfa, int beta) {
    int w = vencedor(t);
    if (w != 0 || count(all(t), '.') == 0) return w;
    int melhor = vezX ? -2 : 2;
    for (int i = 0; i < 9; i++) {
        if (t[i] != '.') continue;
        t[i] = vezX ? 'X' : 'O';
        int v = alfabeta(t, !vezX, alfa, beta);
        t[i] = '.';
        if (vezX) melhor = max(melhor, v), alfa = max(alfa, v);  // X maximiza
        else melhor = min(melhor, v), beta = min(beta, v);       // O minimiza
        if (alfa >= beta) break;                // o adversário evita este ramo
    }
    return melhor;
}

int valor(string t, bool vezX) { return alfabeta(t, vezX, -2, 2); }
