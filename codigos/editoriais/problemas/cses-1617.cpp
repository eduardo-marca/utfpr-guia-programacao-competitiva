#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    const long long MOD = 1'000'000'007;
    long long r = 1;
    for (int i = 0; i < n; i++) r = r * 2 % MOD;  // mais um bit: dobra
    cout << r << '\n';
}
