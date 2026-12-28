#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    int q = count(s.begin(), s.end(), 'o');
    cout << (q % 2 == 1 ? "odd" : "even") << '\n';
}
