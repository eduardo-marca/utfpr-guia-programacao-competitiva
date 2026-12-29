#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    if (n == 2 || n == 3) {
        cout << "NO SOLUTION\n";
        return 0;
    }
    for (int i = 2; i <= n; i += 2) cout << i << ' ';  // primeiro os pares
    for (int i = 1; i <= n; i += 2) cout << i << ' ';  // depois os ímpares
    cout << '\n';
}
