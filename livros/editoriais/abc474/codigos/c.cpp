#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> p(n), a(q);
    for (int& x : p) cin >> x;
    for (int& x : a) cin >> x;

    // Monta a resposta do fim para o começo.
    vector<int> resp;
    vector<bool> usado(n + 1, false);
    auto poe = [&](int x) {
        if (usado[x]) return;  // já entrou por uma operação mais recente
        usado[x] = true;
        resp.push_back(x);
    };
    for (int i = q - 1; i >= 0; i--) poe(a[i]);
    for (int i = n - 1; i >= 0; i--) poe(p[i]);  // os que nunca se moveram

    reverse(resp.begin(), resp.end());
    for (int i = 0; i < n; i++) cout << resp[i] << " \n"[i == n - 1];
}
