#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    set<int> campo;  // camisas em campo, sempre em ordem crescente
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        campo.insert(a);
    }

    // As substituições dependem da ordem: uma de cada vez.
    for (int i = 0; i < m; i++) {
        int sai, entra;
        cin >> sai >> entra;
        campo.erase(sai);
        campo.insert(entra);
    }

    bool primeiro = true;
    for (int camisa : campo) {
        if (!primeiro) cout << ' ';
        cout << camisa;
        primeiro = false;
    }
    cout << '\n';
}
