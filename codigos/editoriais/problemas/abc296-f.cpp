#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n), b(n);
    for (int& x : a) cin >> x;
    for (int& x : b) cin >> x;

    vector<int> sa = a, sb = b;
    sort(sa.begin(), sa.end());
    sort(sb.begin(), sb.end());
    if (sa != sb) {
        cout << "No\n";
        return 0;
    }
    if (adjacent_find(sa.begin(), sa.end()) != sa.end()) {  // há repetidos
        cout << "Yes\n";
        return 0;
    }
    // Sem repetidos: os valores vão de 1 a n.
    vector<int> onde(n + 1);
    for (int i = 0; i < n; i++) onde[a[i]] = i;
    vector<bool> visto(n);
    int trocas = 0;  // um ciclo de tamanho t pede t - 1 trocas
    for (int i = 0; i < n; i++) {
        for (int j = i; !visto[j]; j = onde[b[j]]) {
            visto[j] = true;
            if (onde[b[j]] != i) trocas++;
        }
    }
    cout << (trocas % 2 == 0 ? "Yes" : "No") << '\n';
}
