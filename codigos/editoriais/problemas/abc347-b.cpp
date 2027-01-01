#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.size();
    set<string> partes;
    for (int i = 0; i < n; i++) {
        for (int tam = 1; i + tam <= n; tam++) {
            partes.insert(s.substr(i, tam));
        }
    }
    cout << partes.size() << '\n';
}
