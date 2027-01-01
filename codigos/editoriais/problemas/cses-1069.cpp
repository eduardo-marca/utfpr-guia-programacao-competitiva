#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int atual = 1, melhor = 1;
    for (int i = 1; i < (int)s.size(); i++) {
        if (s[i] == s[i - 1]) atual++;
        else atual = 1;  // a letra mudou: começa outro trecho
        melhor = max(melhor, atual);
    }
    cout << melhor << '\n';
}
