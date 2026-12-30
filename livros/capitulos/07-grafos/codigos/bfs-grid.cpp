// BFS em grade: distância de (sl, sc) até cada célula livre ('.'),
// andando nas 4 direções. Paredes são '#'. O(linhas * colunas).
const int DL[] = {-1, 1, 0, 0}, DC[] = {0, 0, -1, 1};

vector<vi> bfs_grid(const vector<string>& g, int sl, int sc) {
    int n = sz(g), m = sz(g[0]);
    vector<vi> d(n, vi(m, -1));
    queue<pii> q;
    d[sl][sc] = 0, q.push({sl, sc});
    while (!q.empty()) {
        auto [l, c] = q.front();
        q.pop();
        for (int k = 0; k < 4; k++) {
            int nl = l + DL[k], nc = c + DC[k];
            if (nl < 0 || nl >= n || nc < 0 || nc >= m) continue;  // fora
            if (g[nl][nc] == '#' || d[nl][nc] != -1) continue;
            d[nl][nc] = d[l][c] + 1, q.push({nl, nc});
        }
    }
    return d;
}
