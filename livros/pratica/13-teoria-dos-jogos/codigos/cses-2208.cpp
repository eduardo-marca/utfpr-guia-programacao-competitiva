// CSES 2208 (Another Game): uma jogada tira uma moeda de cada pilha de
// um conjunto não vazio de pilhas; quem tira a última vence. O primeiro
// vence se e só se alguma pilha é ímpar. O(n) por caso.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        bool impar = false;
        for (int i = 0; i < n; i++) {
            ll x;
            cin >> x;
            if (x % 2) impar = true;
        }
        cout << (impar ? "first" : "second") << '\n';
    }
}
