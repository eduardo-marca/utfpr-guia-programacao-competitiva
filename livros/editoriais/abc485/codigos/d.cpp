#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string s;
    cin >> n >> s;
    s = " " + s;  // posições de 1 a n, como no enunciado

    // ini: maior posição em que pode começar o terceiro pedaço, ou seja,
    // a menor entre as últimas ocorrências das três letras.
    int ini = n;
    for (char letra : {'A', 'B', 'C'}) {
        size_t p = s.rfind(letra);
        ini = min(ini, p == string::npos ? 0 : (int)p);
    }

    // O primeiro pedaço é s[1..i], e o do meio é s[i+1..j].
    int ultima[3] = {0, 0, 0};  // última ocorrência até j; 0 se não há
    int imin = 0;               // menor i válido; 0 enquanto não existe
    long long total = 0;
    for (int j = 1; j < ini; j++) {  // o terceiro começa em j + 1 <= ini
        ultima[s[j] - 'A'] = j;
        int menor = min({ultima[0], ultima[1], ultima[2]});
        if (menor == 0) continue;  // s[1..j] ainda não tem as três
        if (imin == 0) imin = j;
        // O do meio tem as três letras se i + 1 <= menor.
        total += max(0, menor - imin);
    }
    cout << total << '\n';
}
