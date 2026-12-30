// Codeforces 1365B (Trouble Sort): só se pode trocar dois elementos de
// tipos diferentes (0 e 1). Dá para ordenar? Sim se já está ordenado ou
// se existem os dois tipos. O(n) por caso.
int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vi a(n), b(n);
        for (int& x : a) cin >> x;
        for (int& x : b) cin >> x;
        bool ordenado = is_sorted(all(a));
        bool dois = count(all(b), 0) > 0 && count(all(b), 1) > 0;
        cout << (ordenado || dois ? "Yes" : "No") << '\n';
    }
}
