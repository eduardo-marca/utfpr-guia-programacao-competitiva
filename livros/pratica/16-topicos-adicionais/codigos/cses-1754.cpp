// CSES 1754 (Coin Piles): pilhas a e b; cada jogada tira 1 de uma e 2
// da outra. Dá para esvaziar as duas? Sim se e só se 3 | (a + b) e
// nenhuma pilha passa do dobro da outra. O(1) por caso.
int main() {
    int t;
    cin >> t;
    while (t--) {
        ll a, b;
        cin >> a >> b;
        bool ok = (a + b) % 3 == 0 && a <= 2 * b && b <= 2 * a;
        cout << (ok ? "YES" : "NO") << '\n';
    }
}
