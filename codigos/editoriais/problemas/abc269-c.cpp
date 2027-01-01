#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    cin >> n;
    long long x = 0;
    do {
        cout << x << '\n';
        x = (x - n) & n;  // próximo subconjunto dos bits de n
    } while (x != 0);
}
