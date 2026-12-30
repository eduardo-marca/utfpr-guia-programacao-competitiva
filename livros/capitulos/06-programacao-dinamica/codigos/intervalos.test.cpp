#include "cadeia-matrizes.cpp"
#include "jogo-pontas.cpp"
// custo de uma parentização escrita como "((M0 M1) M2)"
ll custo(const string& s, const vll& d) {
    vector<array<ll, 3>> st;           // {linhas, colunas, custo}
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == 'M') {
            int k = 0; i++;
            while (i < s.size() && isdigit(s[i])) k = k * 10 + (s[i++] - '0');
            i--;
            st.push_back({d[k], d[k + 1], 0});
        } else if (s[i] == ')') {
            auto b = st.back(); st.pop_back();
            auto a = st.back(); st.pop_back();
            assert(a[1] == b[0]);
            st.push_back({a[0], b[1], a[2] + b[2] + a[0] * a[1] * b[1]});
        }
    }
    assert(sz(st) == 1);
    return st[0][2];
}
ll bruto_cadeia(const vll& d, int i, int j) {
    if (i == j) return 0;
    ll r = LLONG_MAX;
    for (int k = i; k < j; k++)
        r = min(r, bruto_cadeia(d, i, k) + bruto_cadeia(d, k + 1, j) + d[i] * d[k + 1] * d[j + 1]);
    return r;
}
ll bruto_jogo(const vll& a, int i, int j) {    // diferença ótima
    if (i > j) return 0;
    return max(a[i] - bruto_jogo(a, i + 1, j), a[j] - bruto_jogo(a, i, j - 1));
}
int main() {
    auto [c, s] = cadeia_matrizes({10, 30, 5, 60});
    assert(c == 4500 && s == "((M0 M1) M2)");
    assert(jogo_pontas({4, 5, 1, 3}) == 8);          // exemplo do CSES
    mt19937 rng(191);
    for (int t = 0; t < 300; t++) {
        int n = 1 + rng() % 8;
        vll d(n + 1);
        for (ll& x : d) x = 1 + rng() % 20;
        auto [cc, ss] = cadeia_matrizes(d);
        assert(cc == bruto_cadeia(d, 0, n - 1) && custo(ss, d) == cc);
        vll a(n);
        for (ll& x : a) x = rng() % 50;
        ll tot = accumulate(all(a), 0LL);
        assert(jogo_pontas(a) * 2 - tot == bruto_jogo(a, 0, n - 1));
    }
}
