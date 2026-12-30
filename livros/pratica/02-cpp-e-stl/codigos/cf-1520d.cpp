// Codeforces 1520D (Same Differences): pares i < j com
// a_j - a_i = j - i, isto é, a_j - j = a_i - i. Conta valores iguais de
// a_i - i com um map. O(n log n) por caso.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        map<int, ll> vistos;  // quantas vezes cada a_i - i já apareceu
        ll pares = 0;
        for (int i = 1; i <= n; i++) {
            int a;
            cin >> a;
            pares += vistos[a - i]++;
        }
        cout << pares << '\n';
    }
}
