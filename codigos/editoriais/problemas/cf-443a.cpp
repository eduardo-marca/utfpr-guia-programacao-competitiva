#include <bits/stdc++.h>
using namespace std;

int main() {
    string linha;
    getline(cin, linha);  // lê até o fim da linha, com os espaços
    set<char> letras;     // guarda cada letra uma vez só
    for (char c : linha) {
        if (c >= 'a' && c <= 'z') letras.insert(c);
    }
    cout << letras.size() << '\n';
}
