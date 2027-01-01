#include <bits/stdc++.h>
using namespace std;

vector<int> funcao_z(const string& s) {
    int n = s.size();
    vector<int> z(n);
    for (int i = 1, l = 0, r = 0; i < n; i++) {
        if (i < r) z[i] = min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) {
            l = i;
            r = i + z[i];
        }
    }
    return z;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string t;
    cin >> n >> t;
    string a = t.substr(0, n), b = t.substr(n);  // as duas metades
    string ra(a.rbegin(), a.rend()), rb(b.rbegin(), b.rend());
    vector<int> z1 = funcao_z(a + rb), z2 = funcao_z(ra + b);
    for (int i = 0; i <= n; i++) {
        // Começo de a (i letras) = fim de rb?
        bool ok1 = (i == 0) || z1[2 * n - i] >= i;
        // Fim de b (n - i letras) = começo de ra?
        bool ok2 = (i == n) || z2[n + i] >= n - i;
        if (ok1 && ok2) {
            cout << t.substr(0, i) << t.substr(n + i) << '\n';
            cout << i << '\n';
            return 0;
        }
    }
    cout << -1 << '\n';
}
