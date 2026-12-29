#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x;
    cin >> n >> x;
    vector<pair<int, int>> v(n);  // (valor, posição na entrada)
    for (int i = 0; i < n; i++) {
        cin >> v[i].first;
        v[i].second = i + 1;
    }
    sort(v.begin(), v.end());

    int i = 0, j = n - 1;
    while (i < j) {
        int soma = v[i].first + v[j].first;
        if (soma == x) {
            cout << v[i].second << ' ' << v[j].second << '\n';
            return 0;
        }
        if (soma < x) i++;  // precisa de um valor maior
        else j--;           // precisa de um valor menor
    }
    cout << "IMPOSSIBLE\n";
}
