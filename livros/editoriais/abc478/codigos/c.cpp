#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    vector<int> b = a;  // como a sequência precisa ficar
    sort(b.begin(), b.end());

    // Primeira e última posição em que a e b diferem.
    int l = 0, r = n - 1;
    while (l < n && a[l] == b[l]) l++;
    while (r > l && a[r] == b[r]) r--;

    // l == n: a já está ordenada, e qualquer escolha serve.
    bool ok = l == n || r - l + 1 <= k;
    cout << (ok ? "Yes" : "No") << '\n';
}
