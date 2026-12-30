#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int& x : a) cin >> x;

    int total = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] == k) total++;  // o próprio ponto i está na altura k
        // Interior do segmento de i a i+1, sem as duas pontas.
        if (i + 1 < n && min(a[i], a[i + 1]) < k && k < max(a[i], a[i + 1]))
            total++;
    }
    cout << total << '\n';
}
