#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    cin >> n;
    long long falta = n * (n + 1) / 2;  // soma de 1 até n
    for (int i = 1; i < n; i++) {
        int x;
        cin >> x;
        falta -= x;  // no fim, sobra só o número que não apareceu
    }
    cout << falta << '\n';
}
