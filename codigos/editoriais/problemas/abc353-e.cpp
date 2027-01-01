#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<array<int, 26>> filho(1);  // trie; 0 indica que não há filho
    vector<long long> passaram(1);    // palavras que passam por cada nó
    long long total = 0;
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        int v = 0;
        for (char c : s) {
            if (filho[v][c - 'a'] == 0) {
                filho[v][c - 'a'] = filho.size();
                filho.push_back({});
                passaram.push_back(0);
            }
            v = filho[v][c - 'a'];
            // Cada palavra anterior que passou aqui divide esta letra.
            total += passaram[v];
            passaram[v]++;
        }
    }
    cout << total << '\n';
}
