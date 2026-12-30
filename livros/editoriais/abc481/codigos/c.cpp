#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;
    map<string, int> id;  // nome -> número da conta
    while (q--) {
        string s;
        cin >> s;
        if (!id.count(s)) {
            int novo = id.size() + 1;  // calculado antes de inserir s
            id[s] = novo;
        }
        cout << id[s] << '\n';
    }
}
