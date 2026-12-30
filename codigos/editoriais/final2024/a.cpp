#include <bits/stdc++.h>
using namespace std;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// Final 2024 A (Append and Panic!): tamanho menos letras distintas. O(|S|).
int main() {
    string s;
    cin >> s;
    cout << sz(s) - sz(set<char>(all(s))) << '\n';
}
