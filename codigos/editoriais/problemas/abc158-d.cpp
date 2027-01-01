#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int q;
    cin >> s >> q;
    deque<char> d(s.begin(), s.end());
    bool invertida = false;  // d está ao contrário da string real?
    while (q--) {
        int t;
        cin >> t;
        if (t == 1) {
            invertida = !invertida;
        } else {
            int f;
            char c;
            cin >> f >> c;
            bool no_comeco = (f == 1);
            // Com d invertido, o começo da string é o fim de d.
            if (no_comeco != invertida) d.push_front(c);
            else d.push_back(c);
        }
    }
    if (invertida) reverse(d.begin(), d.end());
    for (char c : d) cout << c;
    cout << '\n';
}
