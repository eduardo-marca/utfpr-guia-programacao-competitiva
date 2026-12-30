#include <bits/stdc++.h>
using namespace std;
using vi = vector<int>;
#define all(x) (x).begin(), (x).end()

// SBC 2024 K (Karamell): divide as sacolas em duas metades iguais e
// intercala. Mochila com reconstrução: O(n * soma).
int main() {
    int n;
    cin >> n;
    vi a(n);
    for (int& x : a) cin >> x;
    int s = accumulate(all(a), 0);
    vector<vector<bool>> da(n + 1, vector<bool>(s + 1, false));
    da[0][0] = true;                   // da[i][j]: soma j com i sacolas
    for (int i = 0; i < n; i++)
        for (int j = 0; j <= s; j++)
            da[i + 1][j] = da[i][j] || (j >= a[i] && da[i][j - a[i]]);
    if (s % 2 || !da[n][s / 2]) {
        cout << "-1\n";
    } else {
        vi parte[2];
        for (int i = n - 1, j = s / 2; i >= 0; i--) {
            bool bob = !da[i][j];      // sem a sacola i, j não sai
            parte[bob].push_back(a[i]);
            if (bob) j -= a[i];
        }
        int soma[2] = {0, 0};
        for (int i = 0; i < n; i++) {
            int q = soma[1] < soma[0];     // quem recebe agora
            cout << parte[q].back() << " \n"[i == n - 1];
            soma[q] += parte[q].back();
            parte[q].pop_back();
        }
    }
}
