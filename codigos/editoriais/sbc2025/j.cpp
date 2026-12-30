#include <bits/stdc++.h>
using namespace std;
#define sz(x) (int)(x).size()

// SBC 2025 J (João João): níveis de 1 a 4 que faltam. O(1).
int main() {
    set<int> s;
    for (int i = 0; i < 10; i++) {
        int d;
        cin >> d;
        s.insert(d);
    }
    cout << 4 - sz(s) << '\n';
}
