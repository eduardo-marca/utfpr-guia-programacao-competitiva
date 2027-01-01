#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    string menor = s, maior = s;
    for (size_t i = 0; i < s.size(); i++) {
        s = s.substr(1) + s[0];  // a primeira letra vai para o fim
        menor = min(menor, s);
        maior = max(maior, s);
    }
    cout << menor << '\n' << maior << '\n';
}
