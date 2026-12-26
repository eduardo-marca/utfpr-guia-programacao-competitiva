# Configuração do editor

<!-- apostila:inicio -->

Os computadores da Maratona costumam oferecer vários editores (Vim, Emacs, VS Code, Code::Blocks, entre outros). Use o que o time já usa nos treinos. Para o Vim, a configuração mínima abaixo liga números de linha, indentação automática e atalhos para compilar (`F9`) e testar com os exemplos (`F10`, usando o `testar.sh`).

<a id="cod-vimrc" class="ancora"></a>

```vim title="Código A.6 · Arquivo ~/.vimrc mínimo"
--8<-- "A-ambiente-de-prova/vimrc"
```

No VS Code, bastam alguns ajustes nas configurações (`Ctrl+,`):

-   *Tab Size* = 4 e *Insert Spaces* ligado, para manter a indentação igual entre os integrantes do time;

-   *Auto Save* = `afterDelay`, para não compilar uma versão antiga do arquivo;

-   compile e teste no terminal integrado (`Ctrl+'`) com o `testar.sh`, o que funciona igual em qualquer editor.

!!! dica "Dica"

    Antes da prova, combinem um único editor e um único estilo de indentação. Na maratona, várias pessoas mexem no mesmo código; menos surpresas significam menos tempo perdido.

<!-- apostila:fim -->
