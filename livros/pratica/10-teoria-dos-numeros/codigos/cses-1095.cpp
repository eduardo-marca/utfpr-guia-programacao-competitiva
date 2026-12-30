// CSES 1095 (Exponentiation): a^b mod 1e9+7, com 0^0 = 1.
// Exponenciação rápida, O(log b) por consulta.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const ll P = 1000000007;
    int n;
    cin >> n;
    while (n--) {
        ll a, b, r = 1;
        cin >> a >> b;
        for (a %= P; b > 0; b >>= 1, a = a * a % P)
            if (b & 1) r = r * a % P;
        cout << r << '\n';
    }
}
