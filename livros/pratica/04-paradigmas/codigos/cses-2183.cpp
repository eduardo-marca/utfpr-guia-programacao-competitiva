// CSES 2183 (Missing Coin Sum): menor soma que não pode ser formada por
// um subconjunto das moedas. Em ordem crescente, se todas as somas de 1
// a s - 1 são possíveis e a próxima moeda x <= s, passam a ser possíveis
// todas de 1 a s + x - 1. O(n log n).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vll x(n);
    for (ll& v : x) cin >> v;
    sort(all(x));
    ll s = 1;              // invariante: 1..s-1 são possíveis, s ainda não
    for (ll v : x) {
        if (v > s) break;  // nada mais forma s: as moedas restantes são > s
        s += v;
    }
    cout << s << '\n';
}
