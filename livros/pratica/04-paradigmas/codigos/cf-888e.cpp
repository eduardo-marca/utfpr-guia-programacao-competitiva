// Codeforces 888E (Maximum Subsequence): escolher um subconjunto
// (talvez vazio) que maximize (soma) mod m, com n <= 35.
// Meet in the middle: restos das somas de cada metade; para cada resto s
// da esquerda, o melhor par é o maior t da direita com s + t < m (passar
// de m nunca compensa: s + t - m < s, e t = 0 sempre existe).
// O(2^(n/2) n).
int main() {
    int n;
    ll m;
    cin >> n >> m;
    vll a(n);
    for (ll& v : a) cin >> v, v %= m;
    // todas as somas (mod m) de subconjuntos de a[l..r)
    auto somas = [&](int l, int r) {
        vll s = {0};
        for (int i = l; i < r; i++) {
            int t = sz(s);
            for (int j = 0; j < t; j++) s.push_back((s[j] + a[i]) % m);
        }
        return s;
    };
    vll esq = somas(0, n / 2), dir = somas(n / 2, n);
    sort(all(dir));
    ll melhor = 0;
    for (ll s : esq) {
        // maior t com s + t < m, isto é, t <= m - 1 - s
        auto it = upper_bound(all(dir), m - 1 - s);
        melhor = max(melhor, s + *prev(it));  // existe: dir tem o 0
    }
    cout << melhor << '\n';
}
