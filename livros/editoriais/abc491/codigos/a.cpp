#include <bits/stdc++.h>
using namespace std;

int main() {
    string s1, s2;
    int v1, v2;
    cin >> s1 >> v1 >> s2 >> v2;
    if (v1 > v2) cout << s1 << '\n';
    else if (v2 > v1) cout << s2 << '\n';
    else cout << "DRAW\n";
}
