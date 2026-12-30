// CSES 1098 (Nim Game II): Nim em que cada jogada retira 1, 2 ou 3 de
// uma pilha. O Grundy de uma pilha x é x mod 4; a soma de jogos tem
// Grundy igual ao XOR. O(n) por caso.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        int g = 0;
        for (int i = 0; i < n; i++) {
            int x;
            cin >> x;
            g ^= x % 4;
        }
        cout << (g ? "first" : "second") << '\n';
    }
}
