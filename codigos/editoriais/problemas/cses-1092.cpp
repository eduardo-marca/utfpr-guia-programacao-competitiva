#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    cin >> n;
    long long soma = n * (n + 1) / 2;
    if (soma % 2 == 1) {
        cout << "NO\n";
        return 0;
    }
    vector<int> a, b;
    long long falta = soma / 2;  // quanto falta no primeiro conjunto
    for (int i = n; i >= 1; i--) {
        if (i <= falta) {
            a.push_back(i);
            falta -= i;
        } else {
            b.push_back(i);
        }
    }
    cout << "YES\n";
    for (auto& c : {a, b}) {
        cout << c.size() << '\n';
        for (int v : c) cout << v << ' ';
        cout << '\n';
    }
}
