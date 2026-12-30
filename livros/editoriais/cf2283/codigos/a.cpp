#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int l, r;
        cin >> l >> r;
        int total = r - l + 1;
        int ficam = 1;  // sem o zero na lousa, só dá para deixar um número
        if (l <= 0 && 0 <= r) {
            int a = min(-l, r);  // -a, ..., a somam zero
            ficam = min(total, 2 * a + 2);  // o bloco e mais um número
        }
        cout << total - ficam << '\n';
    }
}
