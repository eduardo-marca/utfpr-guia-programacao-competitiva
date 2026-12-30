#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& v : a) cin >> v;

    bool achou = false;
    for (int s = 0; s < (1 << n); s++) {  // bit i ligado: gira ao contrário
        int angulo = 0;
        for (int i = 0; i < n; i++) angulo += (s >> i & 1) ? -a[i] : a[i];
        if (angulo % 360 == 0) achou = true;
    }
    cout << (achou ? "YES" : "NO") << '\n';
}
