#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        bool impar = false;
        while (n--) {
            int x;
            cin >> x;
            if (x % 2 == 1) impar = true;
        }
        cout << (impar ? "first" : "second") << '\n';
    }
}
