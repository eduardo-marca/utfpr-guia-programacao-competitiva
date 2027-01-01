#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n), b(n);
    for (int i = 0; i < n; i++) cin >> a[i] >> b[i];
    vector<int> ordem(n);
    iota(ordem.begin(), ordem.end(), 0);
    sort(ordem.begin(), ordem.end(), [&](int i, int j) {
        // Compara a[i]/(a[i]+b[i]) com a[j]/(a[j]+b[j]) sem dividir.
        long long x = a[i] * b[j], y = a[j] * b[i];
        if (x != y) return x > y;
        return i < j;
    });
    for (int i : ordem) cout << i + 1 << ' ';
    cout << '\n';
}
