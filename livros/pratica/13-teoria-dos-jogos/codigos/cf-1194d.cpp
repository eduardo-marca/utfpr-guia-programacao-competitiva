// Codeforces 1194D (1-2-K Game): a ficha está na casa n e anda 1, 2
// ou k casas para a esquerda (sem passar de 0); quem não pode jogar
// perde; Alice começa. Padrão das posições: se 3 não divide k, Bob
// vence quando n % 3 == 0; senão, o padrão repete com período k + 1.
// O(1) por caso.
int main() {
    int t;
    cin >> t;
    while (t--) {
        ll n, k;
        cin >> n >> k;
        bool bob;
        if (k % 3 != 0) {
            bob = n % 3 == 0;
        } else {
            ll r = n % (k + 1);
            bob = (r != k) && r % 3 == 0;
        }
        cout << (bob ? "Bob" : "Alice") << '\n';
    }
}
