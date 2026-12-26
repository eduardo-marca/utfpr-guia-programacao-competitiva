// Padrão para problemas com t casos de teste: cada caso é resolvido
// por solve(), e tudo o que pertence ao caso é declarado dentro dela.
void solve() {
    int n;
    cin >> n;
    vll a(n);
    for (ll& x : a) cin >> x;
    cout << *max_element(all(a)) << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
}
