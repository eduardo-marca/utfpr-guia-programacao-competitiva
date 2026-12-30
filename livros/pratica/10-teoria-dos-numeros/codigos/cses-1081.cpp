// CSES 1081 (Common Divisors): maior mdc entre dois números da lista.
// O mdc de um par é g se e só se ambos são múltiplos de g e nenhum g
// maior serve: testa g de M para baixo, contando os múltiplos de g.
// O(M log M), M = 1e6 (soma harmônica).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const int M = 1000000;
    int n;
    cin >> n;
    vi freq(M + 1, 0);
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        freq[x]++;
    }
    for (int g = M; g >= 1; g--) {
        int c = 0;
        for (int k = g; k <= M && c < 2; k += g) c += freq[k];
        if (c >= 2) {
            cout << g << '\n';
            break;
        }
    }
}
