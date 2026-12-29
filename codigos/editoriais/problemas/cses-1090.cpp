#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x;
    cin >> n >> x;
    vector<int> p(n);
    for (int& v : p) cin >> v;
    sort(p.begin(), p.end());

    int leve = 0, pesada = n - 1, gondolas = 0;
    while (leve <= pesada) {
        // A mais pesada sempre vai; a mais leve vai junto se couber.
        if (leve < pesada && p[leve] + p[pesada] <= x) leve++;
        pesada--;
        gondolas++;
    }
    cout << gondolas << '\n';
}
