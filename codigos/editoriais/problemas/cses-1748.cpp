#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> x(n);
    for (int& v : x) cin >> v;
    vector<int> valores = x;
    sort(valores.begin(), valores.end());
    valores.erase(unique(valores.begin(), valores.end()), valores.end());

    // bit guarda, por valor, quantas subsequências terminam nele.
    vector<int> bit(valores.size() + 1);
    int total = 0;
    for (int v : x) {
        int k = lower_bound(valores.begin(), valores.end(), v) -
                valores.begin() + 1;
        int novas = 1;  // só o próprio elemento
        for (int i = k - 1; i > 0; i -= i & -i) {
            novas = (novas + bit[i]) % MOD;
        }
        for (int i = k; i < (int)bit.size(); i += i & -i) {
            bit[i] = (bit[i] + novas) % MOD;
        }
        total = (total + novas) % MOD;
    }
    cout << total << '\n';
}
