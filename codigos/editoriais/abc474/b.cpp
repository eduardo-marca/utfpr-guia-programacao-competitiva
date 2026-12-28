#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    bool ok = true;
    for (int i = 0; i < n; i++) {
        int p;
        cin >> p;
        // Contando a partir de 0, a posição i e o assento p - 1 precisam
        // cair no mesmo grupo de 10.
        if ((p - 1) / 10 != i / 10) ok = false;
    }
    cout << (ok ? "Yes" : "No") << '\n';
}
