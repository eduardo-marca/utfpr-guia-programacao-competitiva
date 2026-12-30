// CSES 1194 (Monsters): sair da grade por uma borda sem nunca dividir uma
// célula com um monstro. BFS de várias origens a partir dos monstros dá
// o instante mais cedo em que cada célula pode ser ocupada; uma BFS a
// partir de A só entra em células que alcança ANTES dos monstros.
// O(n m).
const int DL[] = {1, -1, 0, 0}, DC[] = {0, 0, -1, 1};
const char DIR[] = "DULR";

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<string> g(n);
    for (auto& s : g) cin >> s;
    const int INF = INT_MAX;
    vector<vi> dm(n, vi(m, INF)), da(n, vi(m, INF)), dir(n, vi(m, -1));
    queue<pii> q;
    pii a;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            if (g[i][j] == 'M') dm[i][j] = 0, q.push({i, j});
            if (g[i][j] == 'A') a = {i, j};
        }
    auto bfs = [&](vector<vi>& d, bool eh_a) {
        while (!q.empty()) {
            auto [l, c] = q.front();
            q.pop();
            for (int k = 0; k < 4; k++) {
                int nl = l + DL[k], nc = c + DC[k];
                if (nl < 0 || nl >= n || nc < 0 || nc >= m) continue;
                if (g[nl][nc] == '#' || d[nl][nc] != INF) continue;
                // A só entra se chega antes do primeiro monstro
                if (eh_a && d[l][c] + 1 >= dm[nl][nc]) continue;
                d[nl][nc] = d[l][c] + 1, dir[nl][nc] = k;
                q.push({nl, nc});
            }
        }
    };
    bfs(dm, false);
    da[a.first][a.second] = 0, q.push(a);
    bfs(da, true);
    pii saida = {-1, -1};
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if ((i == 0 || j == 0 || i == n - 1 || j == m - 1) &&
                da[i][j] != INF)
                saida = {i, j};
    if (saida.first == -1) {
        cout << "NO\n";
    } else {
        string cam;                     // refaz o caminho de trás para frente
        for (auto [l, c] = saida; pii(l, c) != a;) {
            int k = dir[l][c];
            cam += DIR[k], l -= DL[k], c -= DC[k];
        }
        reverse(all(cam));
        cout << "YES\n" << sz(cam) << '\n' << cam << '\n';
    }
}
