// CSES 1662 (Subarray Divisibility): quantos subvetores têm soma
// divisível por n? Dois prefixos com o mesmo resto módulo n delimitam um
// subvetor bom. O(n) tempo e memória.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vll quantos(n, 0);   // quantos[r]: prefixos já vistos com resto r
    quantos[0] = 1;      // o prefixo vazio
    ll s = 0, total = 0;
    for (int i = 0; i < n; i++) {
        ll x;
        cin >> x;
        s = ((s + x) % n + n) % n;  // resto em [0, n), mesmo com x < 0
        total += quantos[s]++;
    }
    cout << total << '\n';
}
