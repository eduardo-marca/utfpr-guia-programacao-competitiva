#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<tuple<string, int, int>> lista;
    for (int i = 1; i <= n; i++) {
        string cidade;
        int nota;
        cin >> cidade >> nota;
        // A nota negativa faz a maior nota vir primeiro.
        lista.push_back({cidade, -nota, i});
    }
    sort(lista.begin(), lista.end());
    for (auto& [cidade, nota, numero] : lista) cout << numero << '\n';
}
