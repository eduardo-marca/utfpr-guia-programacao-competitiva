#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    string pilha;  // o que sobrou até agora; o topo é o fim
    for (char c : s) {
        pilha += c;
        int k = pilha.size();
        if (k >= 3 && pilha.compare(k - 3, 3, "ABC") == 0) {
            pilha.resize(k - 3);  // tira as três letras do topo
        }
    }
    cout << pilha << '\n';
}
