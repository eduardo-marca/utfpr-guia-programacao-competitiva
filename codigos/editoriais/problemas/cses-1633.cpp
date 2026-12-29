#include <bits/stdc++.h>
using namespace std;

int main() {
    const int MOD = 1'000'000'007;
    int n;
    cin >> n;
    // maneiras[s]: quantas sequências de lançamentos têm soma s
    vector<int> maneiras(n + 1, 0);
    maneiras[0] = 1;  // a sequência vazia
    for (int s = 1; s <= n; s++)
        for (int face = 1; face <= 6 && face <= s; face++)
            maneiras[s] = (maneiras[s] + maneiras[s - face]) % MOD;
    cout << maneiras[n] << '\n';
}
