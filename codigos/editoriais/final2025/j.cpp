#include <bits/stdc++.h>
using namespace std;
#define sz(x) (int)(x).size()

// Final 2025 J (Judgmental Crowd): ocorrências de cada palavra. O(|S|).
int main() {
    string s;
    cin >> s;
    int r = 0;
    for (int i = 0; i < sz(s); i++) {
        r += s.compare(i, 2, "ha") == 0;
        r -= s.compare(i, 5, "boooo") == 0;
        r += 3 * (s.compare(i, 5, "bravo") == 0);
    }
    cout << r << '\n';
}
