// Flood fill: regiões de uma grade n x m, com 4 vizinhos por célula.
// livre(l, c, k) diz se dá para sair de (l, c) na direção k (0 cima,
// 1 baixo, 2 esquerda, 3 direita); só é chamada se o vizinho existe.
// id[l][c] = número da região; tam[r] = células da região r. O(n m).
struct FloodFill {
    vector<vi> id;
    vi tam;
    template <class F>
    FloodFill(int n, int m, F livre) : id(n, vi(m, -1)) {
        const int DL[] = {-1, 1, 0, 0}, DC[] = {0, 0, -1, 1};
        for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) {
            if (id[i][j] != -1) continue;
            vector<pii> fila = {{i, j}};
            id[i][j] = sz(tam);
            for (int q = 0; q < sz(fila); q++) {
                auto [l, c] = fila[q];
                for (int k = 0; k < 4; k++) {
                    int x = l + DL[k], y = c + DC[k];
                    if (x < 0 || x >= n || y < 0 || y >= m) continue;
                    if (id[x][y] != -1 || !livre(l, c, k)) continue;
                    id[x][y] = sz(tam), fila.push_back({x, y});
                }
            }
            tam.push_back(sz(fila));
        }
    }
};

// Regiões de letras iguais: só passa entre células com a mesma letra.
FloodFill regioes_iguais(const vector<string>& g) {
    return FloodFill(sz(g), sz(g[0]), [&](int l, int c, int k) {
        const int DL[] = {-1, 1, 0, 0}, DC[] = {0, 0, -1, 1};
        return g[l][c] == g[l + DL[k]][c + DC[k]];
    });
}

// Paredes ENTRE as células: poligonal fechada p[0], p[1], ..., p[0], de
// lados paralelos aos eixos e coordenadas em [1, L-1]. Devolve a área da
// maior região fechada por ela. O(L^2 + comprimento total).
int maior_regiao_fechada(const vector<pii>& p, int L) {
    vector<vector<bool>> h(L + 1, vector<bool>(L + 1)), v = h;
    // h[x][y]: segmento (x, y)-(x+1, y); v[x][y]: (x, y)-(x, y+1)
    for (int i = 0; i < sz(p); i++) {
        auto [x1, y1] = p[i];
        auto [x2, y2] = p[(i + 1) % sz(p)];
        for (int x = min(x1, x2); x < max(x1, x2); x++) h[x][y1] = true;
        for (int y = min(y1, y2); y < max(y1, y2); y++) v[x1][y] = true;
    }
    FloodFill f(L, L, [&](int x, int y, int k) {   // célula [x,x+1]x[y,y+1]
        if (k == 0) return !v[x][y];
        if (k == 1) return !v[x + 1][y];
        return k == 2 ? !h[x][y] : !h[x][y + 1];
    });
    int melhor = 0;                                // região 0 = lado de fora
    for (int r = 1; r < sz(f.tam); r++) melhor = max(melhor, f.tam[r]);
    return melhor;
}
