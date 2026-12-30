// Codeforces 1537D (Deleting Divisors): de n, subtrai-se um divisor d
// de n com 1 < d < n; quem não pode jogar perde; Alice começa. Ímpar:
// Bob; par que não é potência de 2: Alice; 2^k: Alice se k é par.
// O(log n) por caso.
int main() {
    int t;
    cin >> t;
    while (t--) {
        ll n;
        cin >> n;
        bool alice;
        if (n % 2 == 1) {
            alice = false;
        } else if (n & (n - 1)) {   // par e não potência de 2
            alice = true;
        } else {
            alice = __builtin_ctzll(n) % 2 == 0;
        }
        cout << (alice ? "Alice" : "Bob") << '\n';
    }
}
