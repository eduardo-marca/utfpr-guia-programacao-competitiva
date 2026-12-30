// CSES 1091 (Concert Tickets): cada cliente compra o ingresso mais caro
// que não passa do seu limite; o ingresso sai do estoque.
// multiset com upper_bound e remoção de UMA cópia. O((n + m) log n).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    multiset<ll> ingressos;
    for (int i = 0; i < n; i++) {
        ll h;
        cin >> h;
        ingressos.insert(h);
    }
    while (m--) {
        ll t;
        cin >> t;
        auto it = ingressos.upper_bound(t);  // primeiro preço > t
        if (it == ingressos.begin()) {
            cout << -1 << '\n';              // todos custam mais que t
        } else {
            --it;                            // o maior preço <= t
            cout << *it << '\n';
            ingressos.erase(it);             // apaga só esta cópia
        }
    }
}
