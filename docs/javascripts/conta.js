/* Conta opcional: leva o progresso de um aparelho a outro.

   O navegador continua sendo o lugar de onde as páginas leem o progresso. Aqui se
   guarda também a `base`, cópia do que estava na conta na última sincronização: a
   diferença entre ela e o progresso atual é o que mudou neste aparelho, inclusive
   as marcas desfeitas, e só essa diferença é aplicada sobre o que está na conta.

   Sem conta, nada é enviado. O servidor fica todo em conta-firebase.js. */
(() => {
  /* Configuração do app web, do console do Firebase. Não é segredo: quem protege os
     dados são as regras de firebase/firestore.rules. */
  const FIREBASE = {
    apiKey: "AIzaSyBms_Bpz9Bamg8M02eBfPli2M03NW72FY0",
    authDomain: "guia-utfpr.firebaseapp.com",
    projectId: "guia-utfpr",
    storageBucket: "guia-utfpr.firebasestorage.app",
    messagingSenderId: "118859583781",
    appId: "1:118859583781:web:686cb9c0eafcbbd01e0acc",
  };

  const ESPERA = 1500; /* junta marcas seguidas em uma gravação só */
  const VALIDADE = 60000; /* antes disso, não busca de novo sem mudança local */
  const PREFIXO = "guia-utfpr:";

  const le = (nome) => {
    try {
      return JSON.parse(localStorage.getItem(PREFIXO + nome));
    } catch {
      return null;
    }
  };
  const grava = (nome, valor) => localStorage.setItem(PREFIXO + nome, JSON.stringify(valor));
  const esquece = (...nomes) => nomes.forEach((n) => localStorage.removeItem(PREFIXO + n));

  /* {uid, email, base, visto, expirou}: existe só enquanto há uma conta neste navegador */
  const Conta = { le: () => le("conta"), grava: (c) => grava("conta", c) };

  /* --- Progresso como três dicionários, para comparar chave a chave --------- */
  const PARTES = ["resolvidos", "estudados", "revisao"];
  const marcas = (lista) =>
    Object.fromEntries((Array.isArray(lista) ? lista : []).filter((x) => typeof x === "string").map((x) => [x, true]));
  const arruma = (p) => ({
    resolvidos: marcas(p?.resolvidos),
    estudados: marcas(p?.estudados),
    revisao: Object.fromEntries(
      Object.entries(p?.revisao ?? {})
        .filter(([, r]) => [0, 1, 2].includes(r?.passo) && Number.isFinite(r.quando))
        .map(([url, { passo, quando }]) => [url, { passo, quando }])
    ),
  });
  const listas = (p) => ({
    resolvidos: Object.keys(p.resolvidos).sort(),
    estudados: Object.keys(p.estudados).sort(),
    revisao: p.revisao,
  });
  const leProgresso = () => arruma(Object.fromEntries(PARTES.map((n) => [n, le(n)])));
  const gravaProgresso = (p) => Object.entries(listas(p)).forEach(([n, v]) => grava(n, v));

  const igual = (a, b) => a === b || (!!a && !!b && a.passo === b.passo && a.quando === b.quando);
  const iguais = (a, b) =>
    PARTES.every((n) => [...new Set([...Object.keys(a[n]), ...Object.keys(b[n])])].every((k) => igual(a[n][k], b[n][k])));

  /* Aplica sobre `destino` o que mudou de `antes` para `depois`. Sem `antes` (primeiro
     login neste navegador), soma os dois; na revisão, vale a data mais próxima. */
  function aplica(antes, depois, destino) {
    const saida = {};
    PARTES.forEach((n) => {
      saida[n] = { ...destino[n] };
      Object.entries(depois[n]).forEach(([k, v]) => {
        if (antes ? igual(antes[n][k], v) : saida[n][k]?.quando <= v.quando) return;
        saida[n][k] = v;
      });
      Object.keys(antes?.[n] ?? {}).forEach((k) => {
        if (!(k in depois[n])) delete saida[n][k];
      });
    });
    return saida;
  }

  /* --- Sincronização ----------------------------------------------------------- */
  let conexao;
  const servidor = () =>
    (conexao ??= import("./conta-firebase.js")
      .then((m) => m.conecta(FIREBASE))
      .catch((erro) => {
        conexao = null; /* sem internet: tenta de novo na próxima */
        throw erro;
      }));

  /* Uma aba por vez mexe na conta */
  const emOrdem = (acao) => (navigator.locks ? navigator.locks.request(`${PREFIXO}conta`, acao) : acao());

  const mudou = (conta) => !conta.base || !iguais(arruma(conta.base), leProgresso());

  let situacao = ""; /* o que o quadro da conta mostra */
  const informa = (texto) => {
    situacao = texto;
    desenha();
  };

  const sincroniza = () =>
    emOrdem(async () => {
      if (!Conta.le() || Conta.le().expirou) return true;
      try {
        const s = await servidor();
        const pessoa = await s.usuario();
        const conta = Conta.le();
        if (!conta) return true;
        if (pessoa?.uid !== conta.uid) {
          Conta.grava({ ...conta, expirou: true });
          informa("");
          return false;
        }
        const base = conta.base && arruma(conta.base);
        const antes = leProgresso();
        let naConta;
        await s.troca(conta.uid, (remoto) => {
          naConta = null;
          if (!remoto && base) return null; /* a conta foi excluída em outro aparelho */
          const atual = arruma(remoto);
          naConta = aplica(base, antes, atual);
          return remoto && iguais(naConta, atual) ? null : listas(naConta);
        });
        if (!naConta) {
          esquece("conta");
          await s.sai();
          informa("Esta conta foi excluída. O progresso continua salvo neste navegador.");
          return false;
        }
        /* o que foi marcado enquanto a resposta não vinha */
        const agora = leProgresso();
        const final = aplica(antes, agora, naConta);
        if (!iguais(final, agora)) gravaProgresso(final);
        Conta.grava({ uid: conta.uid, email: conta.email, base: listas(naConta), visto: Date.now() });
        /* as páginas já se atualizam quando outra aba muda o progresso */
        if (!iguais(final, agora)) window.dispatchEvent(new StorageEvent("storage"));
        if (!iguais(final, naConta)) agenda();
        informa("Progresso sincronizado.");
        return true;
      } catch (erro) {
        console.warn("Conta:", erro);
        informa("Não foi possível sincronizar agora. As marcas estão salvas neste navegador e serão enviadas depois.");
        return false;
      }
    });

  let espera;
  function agenda() {
    clearTimeout(espera);
    if (Conta.le()) espera = setTimeout(sincroniza, ESPERA);
  }
  function confere() {
    const conta = Conta.le();
    if (conta && !conta.expirou && (mudou(conta) || Date.now() - conta.visto > VALIDADE)) sincroniza();
  }

  /* --- Quadro da conta, em Meu treino ----------------------------------------- */
  const cria = (nome, texto = "") => Object.assign(document.createElement(nome), { textContent: texto });
  let ocupado = false;
  let confirmando = false;
  let pessoa = null;

  /* Enquanto a ação corre, os botões ficam desligados. */
  const botao = (texto, acao) => {
    const b = Object.assign(cria("button", texto), { type: "button", disabled: ocupado });
    b.addEventListener("click", async () => {
      ocupado = true;
      desenha();
      try {
        await acao();
      } catch (erro) {
        console.warn("Conta:", erro);
        situacao =
          erro.code === "auth/popup-blocked"
            ? "O navegador bloqueou a janela do Google. Permita pop-ups para este site e tente de novo."
            : "Não deu certo. Confira a internet e tente de novo.";
      }
      ocupado = false;
      desenha();
    });
    return b;
  };

  async function entra() {
    situacao = "";
    const quem = await (await servidor()).entra();
    if (!quem) return;
    pessoa = quem;
    await emOrdem(() => {
      const conta = Conta.le();
      /* Sessão vencida de outra pessoa: as marcas daqui são dela e não entram nesta conta.
         Mesmo e-mail com outro uid é a mesma pessoa, que excluiu a conta e criou outra. */
      if (conta && conta.uid !== quem.uid && conta.email !== quem.email) {
        esquece(...PARTES, "treino");
        window.dispatchEvent(new StorageEvent("storage"));
      }
      Conta.grava({ uid: quem.uid, email: quem.email, base: conta?.uid === quem.uid ? conta.base : null, visto: 0 });
    });
    await sincroniza();
  }

  async function sai() {
    /* Só tira o progresso daqui depois de garantir que tudo chegou à conta. */
    if (!(await sincroniza()) || (Conta.le() && mudou(Conta.le()))) {
      if (Conta.le() && !Conta.le().expirou) {
        situacao = "Ainda há progresso que não chegou à conta. Confira a internet e tente sair de novo.";
      }
      return;
    }
    await emOrdem(async () => {
      await (await servidor()).sai();
      esquece("conta", ...PARTES, "treino");
    });
    location.reload();
  }

  async function exclui() {
    await emOrdem(async () => {
      if (!(await (await servidor()).exclui())) return;
      esquece("conta");
      situacao = "Conta excluída. O progresso continua salvo neste navegador.";
    });
    confirmando = false;
  }

  function desenha() {
    const quadro = document.getElementById("conta-quadro");
    if (!quadro) return;
    const conta = Conta.le();
    const itens = [];
    if (!FIREBASE) itens.push(cria("p", "A sincronização ainda não está disponível."));
    else if (!conta || conta.expirou) {
      if (conta) itens.push(cria("p", "Sua sessão terminou. Entre de novo para voltar a sincronizar."));
      itens.push(botao("Entrar com o Google", entra));
    } else if (confirmando) {
      itens.push(
        cria("p", "Isso apaga a conta e o progresso guardado nela. O deste navegador não é apagado. O Google vai pedir seu login para confirmar."),
        botao("Excluir minha conta", exclui),
        botao("Cancelar", () => (confirmando = false))
      );
    } else {
      if (pessoa) itens.push(cria("p", `Conectado como ${pessoa.nome || pessoa.email}${pessoa.nome && pessoa.email ? ` (${pessoa.email})` : ""}.`));
      itens.push(botao("Sair", sai), botao("Excluir conta", () => (confirmando = true)));
    }
    const aviso = cria("span", ocupado ? "Aguarde…" : situacao);
    aviso.setAttribute("role", "status");
    quadro.replaceChildren(...itens, aviso);
  }

  function montaQuadro() {
    const quadro = document.getElementById("conta-quadro");
    if (!quadro) return;
    desenha();
    if (!FIREBASE) return;
    /* Carrega antes do clique: depois de uma espera, o navegador bloquearia a janela. */
    new IntersectionObserver(async ([visto], observador) => {
      if (!visto.isIntersecting) return;
      observador.disconnect();
      try {
        const quem = await (await servidor()).usuario();
        if (quem?.uid === Conta.le()?.uid) pessoa = quem;
        desenha();
      } catch {
        /* sem internet: o clique tenta de novo */
      }
    }, { rootMargin: "300px" }).observe(quadro);
  }

  document.addEventListener("DOMContentLoaded", () => {
    montaQuadro();
    if (!FIREBASE) return;
    confere();
    document.addEventListener("progresso", agenda);
    window.addEventListener("online", confere);
    document.addEventListener("visibilitychange", confere);
    window.addEventListener("storage", desenha);
  });
})();
