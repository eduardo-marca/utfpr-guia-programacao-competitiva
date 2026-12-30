#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1'000'000'007;

long long potencia(long long a, long long b) {
    long long r = 1;
    while (b > 0) {
        if (b % 2 == 1) r = r * a % MOD;
        a = a * a % MOD;
        b /= 2;
    }
    return r;
}

// Como MOD é primo, a^(MOD - 2) é o inverso de a.
long long inverso(long long a) { return potencia(a, MOD - 2); }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = s.size();
    vector<long long> fat(n + 1, 1);
    for (int i = 1; i <= n; i++) fat[i] = fat[i - 1] * i % MOD;

    vector<int> vezes(26, 0);
    for (char c : s) vezes[c - 'a']++;

    long long resposta = fat[n];
    for (int k : vezes) resposta = resposta * inverso(fat[k]) % MOD;
    cout << resposta << '\n';
}
