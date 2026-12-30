// CSES 1099 (Stair Game): bolas nos degraus 1..n; uma jogada leva
// bolas do degrau k != 1 para o k - 1. Staircase Nim com o degrau 1 no
// papel do chão: só os degraus a distância ímpar dele (2, 4, 6, ...)
// importam, e o jogo é um Nim com eles. O(n) por caso.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        ll x = 0;
        for (int i = 1; i <= n; i++) {
            ll p;
            cin >> p;
            if (i % 2 == 0) x ^= p;     // degraus 2, 4, 6, ...
        }
        cout << (x ? "first" : "second") << '\n';
    }
}
