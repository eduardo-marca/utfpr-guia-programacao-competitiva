#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> x(n), y(n);
    for (int i = 0; i < n; i++) cin >> x[i] >> y[i];

    // As somas parciais podem passar de long long; o total, não.
    __int128 soma = 0;
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;  // o último se liga ao primeiro
        soma += (__int128)x[i] * y[j] - (__int128)x[j] * y[i];
    }
    if (soma < 0) soma = -soma;  // vértices em sentido horário
    cout << (long long)soma << '\n';
}
