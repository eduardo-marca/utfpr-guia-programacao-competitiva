// Codeforces 1029C (Maximal Intersection): tirar exatamente um segmento
// para maximizar o tamanho da interseção dos outros, max(0, minR - maxL).
// Prefixos e sufixos de max l e min r: tirar i combina o prefixo até
// i - 1 com o sufixo a partir de i + 1. O(n).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vll l(n), r(n);
    for (int i = 0; i < n; i++) cin >> l[i] >> r[i];
    const ll INF = LLONG_MAX;
    // pl[i], pr[i]: max l e min r de 0..i-1; sl[i], sr[i]: de i..n-1
    vll pl(n + 1, -INF), pr(n + 1, INF), sl(n + 1, -INF), sr(n + 1, INF);
    for (int i = 0; i < n; i++)
        pl[i + 1] = max(pl[i], l[i]), pr[i + 1] = min(pr[i], r[i]);
    for (int i = n - 1; i >= 0; i--)
        sl[i] = max(sl[i + 1], l[i]), sr[i] = min(sr[i + 1], r[i]);
    ll melhor = 0;
    for (int i = 0; i < n; i++) {   // tira o segmento i
        ll L = max(pl[i], sl[i + 1]), R = min(pr[i], sr[i + 1]);
        melhor = max(melhor, R - L);
    }
    cout << melhor << '\n';
}
