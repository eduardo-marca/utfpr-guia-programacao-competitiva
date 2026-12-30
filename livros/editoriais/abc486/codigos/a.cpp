#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string s;
    cin >> n >> s;
    const vector<string> palavra = {"Alpha", "Bravo", "Charlie"};
    for (int i = 0; i < n; i++) {
        if (i > 0) cout << ' ';  // espaço só entre as palavras
        cout << palavra[s[i] - 'A'];
    }
    cout << '\n';
}
