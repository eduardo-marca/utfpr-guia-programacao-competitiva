#include <bits/stdc++.h>
using namespace std;

// Troca cada valor pela posição dele entre os valores distintos (de 1 em
// diante).
void comprime(vector<int>& v) {
    vector<int> d = v;
    sort(d.begin(), d.end());
    d.erase(unique(d.begin(), d.end()), d.end());
    for (int& x : v) x = lower_bound(d.begin(), d.end(), x) - d.begin() + 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int h, w, n;
    cin >> h >> w >> n;
    vector<int> linha(n), coluna(n);
    for (int i = 0; i < n; i++) cin >> linha[i] >> coluna[i];
    comprime(linha);
    comprime(coluna);
    for (int i = 0; i < n; i++) {
        cout << linha[i] << ' ' << coluna[i] << '\n';
    }
}
