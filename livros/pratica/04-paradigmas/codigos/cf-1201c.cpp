// Codeforces 1201C (Maximum Median): n ímpar, até k operações "some 1 a
// um elemento"; maximizar a mediana. Só importam os elementos da mediana
// para cima (ordenados); busca binária na mediana final x: custo de
// levar a metade de cima a pelo menos x. O(n log n + n log k).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    ll k;
    cin >> n >> k;
    vll a(n);
    for (ll& v : a) cin >> v;
    sort(all(a));
    // da(x): com k operações, a mediana chega a x?
    auto da = [&](ll x) {
        ll custo = 0;
        for (int i = n / 2; i < n; i++)
            if (a[i] < x && (custo += x - a[i]) > k) return false;
        return true;
    };
    ll lo = a[n / 2], hi = a[n / 2] + k;  // da(lo) é verdadeiro
    while (lo < hi) {                      // maior x com da(x)
        ll mid = lo + (hi - lo + 1) / 2;
        if (da(mid)) lo = mid;
        else hi = mid - 1;
    }
    cout << lo << '\n';
}
