// CSES 1632 (Movie Festival II): k pessoas, n filmes [a, b); cada pessoa
// vê filmes sem sobreposição (pode começar um no instante em que outro
// termina). Total máximo de filmes vistos.
// Guloso: filmes por ordem de término; cada filme vai para a pessoa que
// ficou livre mais tarde, mas a tempo. O(n log n).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<pll> f(n);                       // {fim, início}
    for (auto& [b, a] : f) cin >> a >> b;
    sort(all(f));
    multiset<ll> livre;                     // quando cada pessoa fica livre
    for (int i = 0; i < k; i++) livre.insert(0);
    int total = 0;
    for (auto [b, a] : f) {
        auto it = livre.upper_bound(a);     // primeiro livre depois de a
        if (it == livre.begin()) continue;  // ninguém chega a tempo
        --it;                               // o livre mais tarde, <= a
        livre.erase(it);
        livre.insert(b);
        total++;
    }
    cout << total << '\n';
}
