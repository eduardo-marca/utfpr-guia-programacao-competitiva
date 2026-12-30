#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n), b(n);
    for (int& x : a) cin >> x;
    for (int& x : b) cin >> x;

    // Procura um tipo de que Takahashi tem mais pedras.
    int melhor = -1;
    for (int i = 0; i < n; i++)
        if (a[i] > b[i]) melhor = i;

    if (melhor == -1) {
        cout << "No\n";
    } else {
        // Esse tipo pesa 10^18, e os outros, 1.
        cout << "Yes\n";
        for (int i = 0; i < n; i++)
            cout << (i == melhor ? 1000000000000000000LL : 1LL)
                 << " \n"[i == n - 1];
    }
}
