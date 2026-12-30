#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int& v : a) cin >> v;

    // vence[p]: quem joga com p pedras na pilha pode forçar a vitória
    vector<bool> vence(k + 1, false);
    for (int p = 1; p <= k; p++)
        for (int x : a)
            if (x <= p && !vence[p - x]) vence[p] = true;
    cout << (vence[k] ? "First" : "Second") << '\n';
}
