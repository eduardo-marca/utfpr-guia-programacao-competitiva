// Codeforces 371C (Hamburgers): receita com pães (B), salsichas (S) e
// queijos (C); há nb, ns, nc em casa, preços pb, ps, pc e r rublos.
// Quantos hambúrgueres, no máximo? Busca binária na resposta x.
// O(|receita| + log r).
int main() {
    string receita;
    ll n[3], p[3], r, precisa[3] = {0, 0, 0};
    cin >> receita >> n[0] >> n[1] >> n[2] >> p[0] >> p[1] >> p[2] >> r;
    for (char c : receita) precisa[c == 'B' ? 0 : c == 'S' ? 1 : 2]++;
    // da(x): o dinheiro basta para fazer x hambúrgueres?
    auto da = [&](ll x) {
        ll custo = 0;
        for (int i = 0; i < 3; i++)
            custo += max(0LL, x * precisa[i] - n[i]) * p[i];
        return custo <= r;
    };
    // da(0) é verdadeiro; com r <= 1e12 e preços >= 1, x = r + 101 nunca dá
    ll lo = 0, hi = r + 101;
    while (lo < hi) {                // maior x com da(x) verdadeiro
        ll mid = lo + (hi - lo + 1) / 2;
        if (da(mid)) lo = mid;
        else hi = mid - 1;
    }
    cout << lo << '\n';
}
