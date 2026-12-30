// Conjunto ordenado com acesso por posição (Policy-Based Data Structures
// do GCC). Além das operações de set, em O(log n):
//   find_by_order(k): iterador para o k-ésimo menor elemento (k a partir de 0)
//   order_of_key(x):  quantidade de elementos estritamente menores que x
// Para aceitar repetidos, guarde pares {valor, índice único}.
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;

template <class T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag,
                         tree_order_statistics_node_update>;
