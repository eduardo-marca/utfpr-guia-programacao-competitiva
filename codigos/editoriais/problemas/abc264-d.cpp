#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    const string alvo = "atcoder";
    int trocas = 0;
    for (int i = 0; i < 7; i++) {
        for (int j = i + 1; j < 7; j++) {
            // s[i] vem antes de s[j], mas deveria vir depois?
            if (alvo.find(s[i]) > alvo.find(s[j])) trocas++;
        }
    }
    cout << trocas << '\n';
}
