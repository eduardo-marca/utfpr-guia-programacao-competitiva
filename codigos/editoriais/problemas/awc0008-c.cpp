#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<long long> soma(n + 1, 0);  // soma[i]: os i primeiros valores
    for (int i = 1; i <= n; i++) {
        long long a;
        cin >> a;
        soma[i] = soma[i - 1] + a;
    }

    int anormais = 0;
    for (int fim = k; fim <= n; fim++)
        if (soma[fim] - soma[fim - k] <= 0) anormais++;
    cout << anormais << '\n';
}
