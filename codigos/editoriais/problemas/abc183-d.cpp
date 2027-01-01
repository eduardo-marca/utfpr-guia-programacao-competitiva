#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int TEMPO = 200000;
    int n;
    long long w;
    cin >> n >> w;
    vector<long long> muda(TEMPO + 1, 0);
    for (int i = 0; i < n; i++) {
        int s, t;
        long long p;
        cin >> s >> t >> p;
        muda[s] += p;  // começa a usar no instante s
        muda[t] -= p;  // no instante t, já parou
    }
    long long uso = 0;
    bool cabe = true;
    for (int t = 0; t <= TEMPO; t++) {
        uso += muda[t];
        if (uso > w) cabe = false;
    }
    cout << (cabe ? "Yes" : "No") << '\n';
}
