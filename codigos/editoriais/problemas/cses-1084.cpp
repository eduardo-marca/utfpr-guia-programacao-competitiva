#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;
    vector<int> a(n), b(m);
    for (int& x : a) cin >> x;
    for (int& x : b) cin >> x;
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());

    int i = 0, j = 0, entregues = 0;
    while (i < n && j < m) {
        if (b[j] < a[i] - k) {
            j++;  // pequeno demais para este e para todos os próximos
        } else if (b[j] > a[i] + k) {
            i++;  // só sobraram apartamentos grandes demais para ele
        } else {
            entregues++;
            i++;
            j++;
        }
    }
    cout << entregues << '\n';
}
