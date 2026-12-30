// Codeforces 1398C (Good Subarrays): quantos subvetores têm soma dos
// dígitos igual ao tamanho? Subtraindo 1 de cada dígito, a condição vira
// "soma zero": dois prefixos iguais. O(n log n) por caso.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        string s;
        cin >> n >> s;
        map<ll, ll> vistos;  // quantos prefixos já tiveram cada soma
        vistos[0] = 1;
        ll p = 0, total = 0;
        for (char c : s) {
            p += (c - '0') - 1;
            total += vistos[p]++;
        }
        cout << total << '\n';
    }
}
