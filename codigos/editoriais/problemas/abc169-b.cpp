#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;

    const long long LIMITE = 1000000000000000000LL;
    // Um zero em qualquer posição decide a resposta.
    if (count(a.begin(), a.end(), 0) > 0) {
        cout << 0 << '\n';
        return 0;
    }
    long long produto = 1;
    for (long long x : a) {
        // produto * x > LIMITE, sem fazer a multiplicação
        if (x > LIMITE / produto) {
            cout << -1 << '\n';
            return 0;
        }
        produto *= x;
    }
    cout << produto << '\n';
}
