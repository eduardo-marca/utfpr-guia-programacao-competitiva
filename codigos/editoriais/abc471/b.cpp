#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    map<string, int> votos;  // resposta em minúsculas -> quantas pessoas
    int melhor = 0;
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        for (char& c : s) c = tolower(c);
        melhor = max(melhor, ++votos[s]);
    }
    cout << melhor << '\n';
}
