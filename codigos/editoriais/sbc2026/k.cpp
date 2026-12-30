#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
#define all(x) (x).begin(), (x).end()

// SBC 2026 K (Contingência): no pior caso, o tipo com menos folga fica
// para o fim. Resposta: soma(C) - min(C - K). O(N).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vi c(n);
    for (int& x : c) cin >> x;
    ll soma = accumulate(all(c), 0LL);
    int folga = INT_MAX;
    for (int x : c) {
        int k;
        cin >> k;
        folga = min(folga, x - k);
    }
    cout << (folga < 0 ? -1 : soma - folga) << '\n';
}
