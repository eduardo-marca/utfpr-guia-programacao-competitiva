#include "digitos.cpp"
bool ok(ll x) {
    string s = to_string(x);
    for (int i = 0; i + 1 < sz(s); i++) if (s[i] == s[i + 1]) return false;
    return true;
}
int main() {
    assert(conta(321) - conta(122) == 171);         // exemplo do CSES: [123, 321]
    vll pre(20001, 0);
    for (int x = 0; x <= 20000; x++) pre[x] = (x ? pre[x - 1] : 0) + ok(x);
    for (int x = 0; x <= 20000; x++) assert(conta(x) == pre[x]);
    assert(conta(-1) == 0);
}
