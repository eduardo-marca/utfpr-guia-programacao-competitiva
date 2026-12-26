# Strings

<!-- apostila:inicio -->

Problemas de strings vão de simples manipulação de texto a algoritmos sofisticados de casamento de padrões. A tarefa central é a busca: dadas uma string $t$ (o texto) e uma string $p$ (o padrão), encontrar todas as ocorrências de $p$ em $t$. A força bruta compara $p$ em cada posição e custa $\bigO{|p| \cdot |t|}$; este capítulo mostra três formas de fazer isso em tempo linear (hashing, função de prefixo e função Z), cada uma com aplicações próprias. As seções seguintes tratam de estruturas mais avançadas (trie, Aho-Corasick, suffix array, autômato de sufixos), de palíndromos (Manacher e árvore de palíndromos) e terminam com a rotação mínima e a fatoração de Lyndon.

**Pré-requisitos:** [Capítulo 2](../02-cpp-e-stl/index.md) (`string` e hashing seguro) e aritmética modular ([Seção 10.3](../10-teoria-dos-numeros/modular.md)).

<!-- apostila:fim -->
