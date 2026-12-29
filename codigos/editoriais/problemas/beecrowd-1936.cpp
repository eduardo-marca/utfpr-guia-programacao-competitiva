#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, quantos = 0;
    cin >> n;
    vector<int> fatorial = {1};  // 1!, 2!, ..., 8!
    for (int i = 2; i <= 8; i++) fatorial.push_back(fatorial.back() * i);
    // Usa o maior fatorial que ainda cabe, quantas vezes der.
    for (int i = (int)fatorial.size() - 1; i >= 0; i--) {
        quantos += n / fatorial[i];
        n %= fatorial[i];
    }
    cout << quantos << '\n';
}
