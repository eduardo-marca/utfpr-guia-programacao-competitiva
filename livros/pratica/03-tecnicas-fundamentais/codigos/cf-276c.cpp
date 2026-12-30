// Codeforces 276C (Little Girl and Maximum Sum): reordenar o vetor para
// maximizar a soma das respostas de q consultas de soma em intervalo.
// Conta quantas consultas cobrem cada posição (vetor de diferenças) e
// casa a posição mais coberta com o maior valor. O(n log n + q).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vll a(n), d(n + 1, 0);
    for (ll& x : a) cin >> x;
    while (q--) {
        int l, r;
        cin >> l >> r;       // 1-indexado
        d[l - 1]++, d[r]--;  // +1 em todas as posições de [l-1, r-1]
    }
    vll cobre(n);
    ll s = 0;
    for (int i = 0; i < n; i++) cobre[i] = (s += d[i]);
    sort(all(a));
    sort(all(cobre));
    ll total = 0;
    for (int i = 0; i < n; i++) total += a[i] * cobre[i];
    cout << total << '\n';
}
