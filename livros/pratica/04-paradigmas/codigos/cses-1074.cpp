// CSES 1074 (Stick Lengths): deixar todos os palitos com o mesmo
// comprimento, com custo |novo - antigo| por palito. O comprimento ótimo
// é a mediana. O(n log n) (ou O(n) com nth_element).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vll p(n);
    for (ll& v : p) cin >> v;
    nth_element(p.begin(), p.begin() + n / 2, p.end());
    ll med = p[n / 2], custo = 0;
    for (ll v : p) custo += abs(v - med);
    cout << custo << '\n';
}
