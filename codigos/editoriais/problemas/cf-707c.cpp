#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    cin >> n;
    if (n <= 2) {
        cout << -1 << '\n';
    } else if (n % 2 == 1) {
        // (c - b) = 1 e (c + b) = n * n
        cout << (n * n - 1) / 2 << ' ' << (n * n + 1) / 2 << '\n';
    } else {
        // (c - b) = 2 e (c + b) = n * n / 2
        cout << n * n / 4 - 1 << ' ' << n * n / 4 + 1 << '\n';
    }
}
