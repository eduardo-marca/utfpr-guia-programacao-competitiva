#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    cin >> n;
    // Há um binomial ímpar para cada subconjunto dos bits 1 de n.
    int uns = __builtin_popcountll(n);
    cout << (1LL << uns) << '\n';
}
