// Codeforces 577B (Modulo Sum): existe uma subsequência não vazia com
// soma divisível por m? Se n >= m, sempre (casa dos pombos nas somas de
// prefixos). Senão, DP dos restos alcançáveis: O(m^2).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vi a(n);
    for (int& x : a) cin >> x;
    bool ok;
    if (n >= m) {
        ok = true;
    } else {
        vector<bool> pode(m, false);        // restos de subsequências não vazias
        for (int x : a) {
            vector<bool> novo = pode;
            novo[x % m] = true;
            for (int r = 0; r < m; r++)
                if (pode[r]) novo[(r + x) % m] = true;
            pode = novo;
        }
        ok = pode[0];
    }
    cout << (ok ? "YES" : "NO") << '\n';
}
