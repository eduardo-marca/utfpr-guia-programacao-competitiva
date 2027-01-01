#include <bits/stdc++.h>
using namespace std;

int main() {
    // Primos até um pouco mais que a raiz de 10^12.
    const int L = 1000100;
    vector<bool> composto(L + 1);
    vector<long long> primos;
    for (long long i = 2; i <= L; i++) {
        if (composto[i]) continue;
        primos.push_back(i);
        for (long long j = i * i; j <= L; j += i) composto[j] = true;
    }
    auto eh_primo = [&](long long x) {
        for (long long p : primos) {
            if (p * p > x) break;
            if (x % p == 0) return false;
        }
        return true;
    };

    int t;
    cin >> t;
    while (t--) {
        long long n;
        cin >> n;
        n++;
        while (!eh_primo(n)) n++;
        cout << n << '\n';
    }
}
