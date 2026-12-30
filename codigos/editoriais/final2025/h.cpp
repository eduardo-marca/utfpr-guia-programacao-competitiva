#include <bits/stdc++.h>
using namespace std;

// Final 2025 H (Harder Horizons): quantos elementos são maiores que todos
// os anteriores. O(N).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, maior = 0, dias = 0;
    cin >> n;
    while (n--) {
        int d;
        cin >> d;
        if (d > maior) maior = d, dias++;
    }
    cout << dias << '\n';
}
