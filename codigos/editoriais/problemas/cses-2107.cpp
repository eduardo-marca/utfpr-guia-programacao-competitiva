#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = s.size();

    vector<int> z(n);
    for (int i = 1, l = 0, r = 0; i < n; i++) {
        // [l, r) é o trecho igual a um prefixo que vai mais longe.
        if (i < r) z[i] = min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) {
            l = i;
            r = i + z[i];
        }
    }

    vector<int> pi(n);
    for (int i = 1; i < n; i++) {
        int k = pi[i - 1];
        while (k > 0 && s[k] != s[i]) k = pi[k - 1];  // tenta a menor
        if (s[k] == s[i]) k++;
        pi[i] = k;
    }

    for (int v : z) cout << v << ' ';
    cout << '\n';
    for (int v : pi) cout << v << ' ';
    cout << '\n';
}
