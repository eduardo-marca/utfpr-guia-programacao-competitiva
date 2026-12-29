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

    for (int k = 0; k < n; k++) {
        // Fixa v[k] e procura um par com a soma que falta, depois dele.
        int falta = x - v[k].first;
        int i = k + 1, j = n - 1;
        while (i < j) {
            int soma = v[i].first + v[j].first;
            if (soma == falta) {
                cout << v[k].second << ' ' << v[i].second << ' '
                     << v[j].second << '\n';
                return 0;
            }
            if (soma < falta) i++;
            else j--;
        }
    }
    cout << "IMPOSSIBLE\n";
}
