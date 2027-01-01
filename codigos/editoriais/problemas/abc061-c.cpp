#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long k;
    cin >> n >> k;
    const int MAIOR = 100000;
    vector<long long> copias(MAIOR + 1, 0);
    for (int i = 0; i < n; i++) {
        int a, b;
        cin >> a >> b;
        copias[a] += b;
    }

    // Anda pelos valores em ordem, descontando as cópias de cada um.
    int valor = 1;
    while (k > copias[valor]) {
        k -= copias[valor];
        valor++;
    }
    cout << valor << '\n';
}
