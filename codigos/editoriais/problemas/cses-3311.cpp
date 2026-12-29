#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        for (int j = 0; j < m; j++) {
            // Casas claras usam A ou B; escuras, C ou D
            string par = (i + j) % 2 == 0 ? "AB" : "CD";
            s[j] = s[j] == par[0] ? par[1] : par[0];
        }
        cout << s << '\n';
    }
}
