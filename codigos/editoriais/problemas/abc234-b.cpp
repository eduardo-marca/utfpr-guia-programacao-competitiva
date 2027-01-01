#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> x(n), y(n);
    for (int i = 0; i < n; i++) cin >> x[i] >> y[i];
    int maior = 0;  // maior distância ao quadrado
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int dx = x[i] - x[j], dy = y[i] - y[j];
            maior = max(maior, dx * dx + dy * dy);
        }
    }
    cout << fixed << setprecision(10) << sqrt(maior) << '\n';
}
