#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    string s;
    cin >> n >> k >> s;
    sort(s.begin(), s.end());

    int peso = 0, usados = 0;
    char ultima = 0;
    for (char c : s)
        if (usados < k && (usados == 0 || c >= ultima + 2)) {
            peso += c - 'a' + 1;
            ultima = c;
            usados++;
        }
    cout << (usados == k ? peso : -1) << '\n';
}
