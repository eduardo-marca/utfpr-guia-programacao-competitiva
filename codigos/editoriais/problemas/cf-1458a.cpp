#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<long long> a(n);
    for (long long& v : a) cin >> v;
    long long g = 0;  // MDC das diferenças, que não dependem de b
    for (long long v : a) g = gcd(g, v - a[0]);
    while (m--) {
        long long b;
        cin >> b;
        cout << gcd(g, a[0] + b) << ' ';
    }
    cout << '\n';
}
