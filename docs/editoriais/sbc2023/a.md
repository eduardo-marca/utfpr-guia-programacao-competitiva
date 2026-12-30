---
title: "Altura Mínima"
description: "Editorial em português de Altura Mínima, da Primeira fase de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Altura Mínima

<!-- editorial:sbc2023/a -->

## Enunciado resumido

Um parque tem $n$ brinquedos, cada um com uma altura mínima $a_i$. Em quantos deles uma pessoa de altura $h$ pode entrar? **Limites:** $n \le 6$; $90 \le h, a_i \le 200$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quem tem exatamente a altura mínima pode entrar?

??? dica "Dica 2"

    Basta um laço com um contador. Aproveite para testar o ambiente e o envio.

## Solução

Conte os $a_i \le h$. A igualdade vale: quem tem exatamente a altura mínima entra. É o problema para o time abrir a prova, testar o ambiente e o envio.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Altura Mínima"
--8<-- "editoriais/sbc2023/a.cpp"
```

**No guia:** [Seção 1.4](../../01-introducao/lendo-problema.md).
