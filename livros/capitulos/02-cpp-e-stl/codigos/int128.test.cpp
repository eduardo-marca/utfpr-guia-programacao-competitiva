#include "int128.cpp"
int main() {
    __int128 p = (__int128)1 << 100;
    assert(para_string(p) == "1267650600228229401496703205376");
    assert(para_string(-p) == "-1267650600228229401496703205376");
    assert(para_string(0) == "0");
    assert(para_int128("-987654321987654321987") * -1 ==
           para_int128("987654321987654321987"));
    __int128 menor = -((__int128)1 << 126) * 2;  // -2^127
    assert(para_string(menor) == "-170141183460469231731687303715884105728");
    ll a = 4000000000000000000LL;  // 4e18: a * a estoura long long
    assert(para_string((__int128)a * a) == "16000000000000000000000000000000000000");
    for (ll v : {0LL, 7LL, -42LL, LLONG_MAX, LLONG_MIN})
        assert(para_int128(para_string(v)) == v);
}
