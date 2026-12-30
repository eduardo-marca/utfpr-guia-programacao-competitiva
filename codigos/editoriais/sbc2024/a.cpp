#include <bits/stdc++.h>
using namespace std;

// SBC 2024 A (Atenção à Reunião): n falas e n - 1 intervalos em k
// minutos. O(1).
int main() {
    int n, k;
    cin >> n >> k;
    cout << (k - (n - 1)) / n << '\n';
}
