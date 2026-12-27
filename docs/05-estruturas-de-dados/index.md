# Estruturas de Dados

<!-- apostila:inicio -->

Muitos problemas pedem para responder, muitas vezes, perguntas sobre um conjunto de dados que também muda: “qual o mínimo deste intervalo?”, “estes dois elementos estão no mesmo grupo?”, “qual a soma deste trecho depois de alterar aquele valor?”. Responder cada pergunta do zero custa $\bigO{n}$, e com $n$ e $q$ da ordem de $10^5$ isso dá $10^{10}$ operações. As estruturas deste capítulo organizam os dados de forma que cada consulta ou atualização custe $\bigO{\log n}$, $\bigO{1}$ ou quase isso.

As seções seguem do mais simples ao mais geral: pilhas e filas monotônicas, a estrutura de conjuntos disjuntos (DSU), a *sparse table* para vetores estáticos, a árvore de Fenwick e a *segment tree*, que resolve a maior parte dos problemas de consultas em intervalos. Depois vêm as variações da segment tree (lazy propagation, versões dinâmica e persistente, merge, merge sort tree, *beats*), a decomposição em raiz quadrada com o algoritmo de Mo e, por fim, a treap, uma árvore de busca balanceada que também opera sobre sequências.

**Pré-requisitos:** Capítulos [2](../02-cpp-e-stl/index.md) e [3](../03-tecnicas-fundamentais/index.md), em especial somas de prefixo, busca binária e manipulação de bits.

<!-- apostila:fim -->
