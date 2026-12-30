// Codeforces 578C (Weakness and Poorness): escolher um real x que
// minimize a fraqueza de a_1 - x, ..., a_n - x, isto é, o maior |soma|
// de um subvetor. A fraqueza é (maior prefixo) - (menor prefixo), uma
// função convexa de x: busca ternária. O(n log(1/eps)).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<double> a(n);
    for (double& v : a) cin >> v;
    auto fraqueza = [&](double x) {
        double p = 0, mx = 0, mn = 0;  // o prefixo vazio vale 0
        for (double v : a) {
            p += v - x;
            mx = max(mx, p), mn = min(mn, p);
        }
        return mx - mn;
    };
    double lo = -1e4, hi = 1e4;  // o ótimo fica entre min a_i e max a_i
    for (int it = 0; it < 100; it++) {
        double m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
        if (fraqueza(m1) < fraqueza(m2)) hi = m2;  // mínimo fora de (m2, hi]
        else lo = m1;                              // mínimo fora de [lo, m1)
    }
    cout << fixed << setprecision(9) << fraqueza((lo + hi) / 2) << '\n';
}
