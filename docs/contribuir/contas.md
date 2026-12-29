# Contas e sincronização

O site é estático e continua no GitHub Pages. O login e o progresso de quem cria conta ficam no Firebase.

| Arquivo | O que faz |
|---|---|
| `docs/javascripts/conta.js` | decide o que sincronizar e monta o quadro da conta em Meu treino |
| `docs/javascripts/conta-firebase.js` | único arquivo que fala com o Firebase |
| `firebase/firestore.rules` | quem pode ler e gravar no banco |
| `docs/privacidade.md` | o que é guardado; atualize se isso mudar |

## Como funciona

As páginas leem e gravam o progresso só no navegador. Com uma conta, `conta.js` guarda também uma cópia do que estava nela na última sincronização. A diferença entre essa cópia e o progresso atual é o que mudou neste aparelho, e só ela é aplicada sobre a conta. Assim, desmarcar um problema também vale nos outros aparelhos, e marcas feitas sem internet sobem depois.

Cada conta tem um documento em `progresso/{uid}`, com `resolvidos`, `estudados`, `revisao` e `atualizado`.

## Configuração

1. No console do Firebase, ative o login com Google e crie um banco Firestore em modo de produção.
2. Em Authentication, Settings, Authorized domains, inclua o domínio do site e, para testar no computador, `localhost`.
3. Copie `firebase/firestore.rules` para a aba Rules do Firestore e publique. **Mudou o arquivo? Publique de novo:** o merge não atualiza as regras.
4. Cole a configuração do app web na constante `FIREBASE`, em `conta.js`. Ela não é secreta. Com `null`, a conta fica desligada.

Use `http://localhost:8000` ao testar com `mkdocs serve`, e não `127.0.0.1`.

## Trocar de servidor

Escreva outro módulo com a função `conecta()` e os mesmos métodos: `usuario`, `entra`, `sai`, `troca` e `exclui`. Depois, mude o `import` em `conta.js`. O `uid` vem do servidor: na mudança, os alunos entram de novo, e o progresso do navegador se soma ao da conta nova.
