#include <bits/stdc++.h>
using namespace std;
using vi = vector<int>;

// Final 2026 G (Gratitude Loop): simulação direta. ult[p] é quem mandou a
// última mensagem para p, ou o vizinho seguinte se ninguém mandou. O(N + M).
int main() {
    int n, m;
    cin >> n >> m;
    vi ult(n), cont(n, 0);
    for (int i = 0; i < n; i++) ult[i] = (i + 1) % n;
    while (m--) {
        int s;
        cin >> s;
        s--;
        int r = ult[s];
        cont[r]++;
        ult[r] = s;
    }
    for (int i = 0; i < n; i++) cout << cont[i] << " \n"[i == n - 1];
}
