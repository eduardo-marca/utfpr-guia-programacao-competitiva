// CSES 1083 (Missing Number): os números de 1 a n, menos um; qual
// falta? A soma de 1..n menos a soma lida. A soma chega a 2 * 10^10:
// long long. O(n).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n, soma = 0;
    cin >> n;
    for (int i = 0; i < n - 1; i++) {
        ll x;
        cin >> x;
        soma += x;
    }
    cout << n * (n + 1) / 2 - soma << '\n';
}
