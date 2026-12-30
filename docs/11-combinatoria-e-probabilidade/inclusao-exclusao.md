# Princípio da inclusão-exclusão

<!-- apostila:inicio -->
<!-- apostila:fim -->

## Exemplos e detalhes

### Como reconhecer a técnica

Use inclusão-exclusão quando o enunciado pede elementos que satisfazem **pelo menos uma** propriedade e você consegue contar interseções de propriedades.

!!! cuidado "Limite de conjuntos"
    A enumeração de subconjuntos custa $O(2^m)$. Ela é adequada para `m` pequeno; a dificuldade real costuma estar em calcular cada interseção e evitar overflow no MMC.
