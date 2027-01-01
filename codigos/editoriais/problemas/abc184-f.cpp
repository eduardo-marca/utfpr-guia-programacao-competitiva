#include <bits/stdc++.h>
using namespace std;

// Somas de todos os subconjuntos de a[ini..fim-1], em ordem crescente.
vector<long long> somas(const vector<long long>& a, int ini, int fim) {
    vector<long long> s = {0};
    for (int i = ini; i < fim; i++) {
        int k = s.size();
        for (int j = 0; j < k; j++) s.push_back(s[j] + a[i]);
    }
    sort(s.begin(), s.end());
    return s;
}

int main() {
    int n;
    long long t;
    cin >> n >> t;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    vector<long long> esq = somas(a, 0, n / 2), dir = somas(a, n / 2, n);

    long long melhor = 0;
    int j = (int)dir.size() - 1;
    for (long long x : esq) {  // x cresce, então o par em dir só recua
        if (x > t) break;
        while (x + dir[j] > t) j--;  // para em dir[0] = 0
        melhor = max(melhor, x + dir[j]);
    }
    cout << melhor << '\n';
}
