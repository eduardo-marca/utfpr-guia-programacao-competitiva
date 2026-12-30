// Prelúdio usado APENAS pelo script de testes (make codigos).
// É injetado com "g++ -include scripts/prelude.hpp" antes de cada código,
// para que os arquivos da apostila não precisem repetir o template.
// Mantenha sincronizado com apendices/A-ambiente-de-prova/codigos/template.cpp.
#pragma once
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;

#ifndef all
#define all(x) (x).begin(), (x).end()
#endif
#ifndef sz
#define sz(x) (int)(x).size()
#endif
