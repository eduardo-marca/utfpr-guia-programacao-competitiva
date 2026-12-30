// CSES 1753 (String Matching): número de ocorrências (com sobreposição)
// do padrão p no texto t. KMP, O(|t| + |p|).
// Cole aqui o KMP da apostila (kmp.cpp):
#include "capitulos/14-strings/codigos/kmp.cpp"

int main() {
    string t, p;
    cin >> t >> p;
    cout << sz(kmp(p, t)) << '\n';
}
