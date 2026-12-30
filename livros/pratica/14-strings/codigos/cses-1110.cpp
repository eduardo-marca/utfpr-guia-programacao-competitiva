// CSES 1110 (Minimal Rotation): a menor rotação lexicográfica de s.
// Duas candidatas que se descartam (ou Duval), O(n).
// Cole aqui a rotação mínima da apostila (lyndon.cpp):
#include "capitulos/14-strings/codigos/lyndon.cpp"

int main() {
    string s;
    cin >> s;
    int i = rotacao_minima(s);
    cout << s.substr(i) + s.substr(0, i) << '\n';
}
