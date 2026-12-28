#include <bits/stdc++.h>
using namespace std;

// Iguais em s se e só se iguais em t, para todo par de posições?
bool mesmo_padrao(const string& s, const string& t) {
    for (size_t i = 0; i < s.size(); i++)
        for (size_t j = i + 1; j < s.size(); j++)
            if ((s[i] == s[j]) != (t[i] == t[j])) return false;
    return true;
}

int main() {
    string s;
    cin >> s;
    int fim = 1;  // os números de |s| algarismos vão de fim/10 a fim - 1
    for (size_t i = 0; i < s.size(); i++) fim *= 10;

    // Crivo de Eratóstenes até fim - 1.
    vector<bool> composto(fim);
    for (int p = 2; p * p < fim; p++)
        if (!composto[p])
            for (int m = p * p; m < fim; m += p) composto[m] = true;

    int resposta = -1;
    for (int p = max(2, fim / 10); p < fim && resposta == -1; p++)
        if (!composto[p] && mesmo_padrao(s, to_string(p))) resposta = p;
    cout << resposta << '\n';
}
