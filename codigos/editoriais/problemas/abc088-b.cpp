#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    sort(a.begin(), a.end(), [](int x, int y) { return x > y; });

    int diferenca = 0;
    for (int i = 0; i < n; i++) {
        if (i % 2 == 0) diferenca += a[i];  // vez de Alice
        else diferenca -= a[i];             // vez de Bob
    }
    cout << diferenca << '\n';
}
