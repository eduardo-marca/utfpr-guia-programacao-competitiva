#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<double> x(n), y(n);
    for (int i = 0; i < n; i++) cin >> x[i] >> y[i];
    vector<int> ordem(n);
    iota(ordem.begin(), ordem.end(), 0);

    double soma = 0;
    int caminhos = 0;
    do {
        for (int i = 0; i + 1 < n; i++) {
            int a = ordem[i], b = ordem[i + 1];
            soma += hypot(x[a] - x[b], y[a] - y[b]);
        }
        caminhos++;
    } while (next_permutation(ordem.begin(), ordem.end()));
    cout << fixed << setprecision(10) << soma / caminhos << '\n';
}
