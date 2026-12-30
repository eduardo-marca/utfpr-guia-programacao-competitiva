#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n);
    for (long long& v : a) cin >> v;

    long long depois = 0;    // MDC dos elementos à direita do atual
    long long resposta = 0;  // MDC dos MMCs já considerados
    for (int i = n - 1; i >= 0; i--) {
        if (depois != 0) resposta = gcd(resposta, lcm(a[i], depois));
        depois = gcd(depois, a[i]);
    }
    cout << resposta << '\n';
}
