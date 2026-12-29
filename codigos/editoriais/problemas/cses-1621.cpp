#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> v(n);
    for (int& x : v) cin >> x;
    sort(v.begin(), v.end());

    int distintos = 1;  // o primeiro valor é sempre novo
    for (int i = 1; i < n; i++)
        if (v[i] != v[i - 1]) distintos++;
    cout << distintos << '\n';
}
