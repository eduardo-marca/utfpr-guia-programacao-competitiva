#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> p(n), q(n), v(n);
    for (int& x : p) cin >> x;
    for (int& x : q) cin >> x;
    iota(v.begin(), v.end(), 1);  // 1, 2, ..., n: a primeira de todas

    int posicao = 0, a = 0, b = 0;
    do {
        posicao++;
        if (v == p) a = posicao;
        if (v == q) b = posicao;
    } while (next_permutation(v.begin(), v.end()));
    cout << abs(a - b) << '\n';
}
