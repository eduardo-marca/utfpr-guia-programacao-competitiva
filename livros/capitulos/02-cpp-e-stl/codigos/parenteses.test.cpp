#include "parenteses.cpp"
// Referência: apaga "()", "[]" e "{}" enquanto existirem.
bool bruta(string s) {
    for (bool mudou = true; mudou;) {
        mudou = false;
        for (string p : {"()", "[]", "{}"}) {
            size_t i = s.find(p);
            if (i != string::npos) s.erase(i, 2), mudou = true;
        }
    }
    return s.empty();
}
int main() {
    assert(balanceada("{[]()}") && !balanceada("([)]") && !balanceada("(("));
    assert(!balanceada(")(") && balanceada(""));
    mt19937 rng(3);
    for (int it = 0; it < 20000; it++) {
        string s(rng() % 9, ' ');
        for (char& c : s) c = "()[]{}"[rng() % (it % 2 ? 6 : 4)];
        assert(balanceada(s) == bruta(s));
    }
}
