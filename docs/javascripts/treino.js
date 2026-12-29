/* Trilha com progresso, sorteio de treino, fila de revisão e cópia do progresso.
   Tudo fica no navegador (e na conta, se houver: conta.js); os problemas
   resolvidos são os de script.js. */
(() => {
  const DIA = 86400000;
  const INTERVALOS = [7, 21, 60]; /* dias até refazer, a cada acerto */
  const MINUTOS = { 1: 30, 2: 60, 3: 90, 4: 120 }; /* tempo sugerido por nível */

  const guarda = (nome, vazio) => {
    const chave = `guia-utfpr:${nome}`;
    return {
      le() {
        try {
          return JSON.parse(localStorage.getItem(chave)) ?? vazio();
        } catch {
          return vazio();
        }
      },
      grava(valor) {
        try {
          localStorage.setItem(chave, JSON.stringify(valor));
        } catch {
          /* navegação privada: nada é guardado */
        }
        document.dispatchEvent(new Event("progresso"));
      },
    };
  };
  const Estudados = guarda("estudados", () => []); /* páginas da trilha */
  const Revisao = guarda("revisao", () => ({})); /* url: {passo, quando} */
  const Sessao = guarda("treino", () => null); /* {inicio, fim, itens: [{url, resultado, visto}]} */

  const cria = (nome, texto = "", atributos = {}) => {
    const e = document.createElement(nome);
    e.textContent = texto;
    Object.entries(atributos).forEach(([a, v]) => e.setAttribute(a, v));
    return e;
  };
  const botao = (texto, acao) => {
    const b = cria("button", texto, { type: "button" });
    b.addEventListener("click", acao);
    return b;
  };
  const conta = (n, um, varios) => `${n} ${n === 1 ? um : varios}`;
  const data = (ms) => new Date(ms).toLocaleDateString("pt-BR", { day: "numeric", month: "short" });

  const agenda = (url, passo) => {
    const quando = new Date();
    quando.setHours(0, 0, 0, 0);
    quando.setDate(quando.getDate() + INTERVALOS[passo]);
    Revisao.grava({ ...Revisao.le(), [url]: { passo, quando: quando.getTime() } });
    return quando.getTime();
  };
  const tiraDaRevisao = (url) => {
    const fila = Revisao.le();
    delete fila[url];
    Revisao.grava(fila);
  };
  const vencidas = () => Object.values(Revisao.le()).filter((r) => r.quando <= Date.now()).length;

  /* --- Em qualquer lista: marcar um problema oferece a revisão ------------- */
  function ofereceRevisao() {
    document.addEventListener("change", (e) => {
      if (!e.target.matches(".problema__feito")) return;
      const url = e.target.dataset.problema;
      /* nos editoriais, há problemas que não estão nas listas e não entram na fila */
      const corpo = e.target.closest(".problema:not([data-sem-revisao])")?.querySelector(".problema__corpo");
      if (!corpo) return;
      corpo.querySelector(".problema__refazer")?.remove();
      if (!e.target.checked || Revisao.le()[url]) return;
      const linha = cria("span", "Precisou de ajuda? ", { class: "problema__refazer", role: "status" });
      linha.append(botao("Refazer daqui a 7 dias", () => {
        linha.textContent = `Na fila de revisão para ${data(agenda(url, 0))} `;
        linha.append(botao("Desfazer", () => {
          tiraDaRevisao(url);
          linha.remove();
        }));
      }));
      corpo.append(linha);
    });
  }

  /* --- Em todo o site: quantos problemas há para refazer hoje --------------- */
  function avisaRevisao() {
    /* "Meu treino" só está no menu dentro de Praticar; nas outras páginas, o número vai em Praticar */
    const links = [...document.querySelectorAll("a.md-tabs__link, a.md-nav__link")].filter(
      (a) => !a.hash && /\/praticar\/(treino\/)?$/.test(a.pathname)
    );
    const inicio = document.getElementById("para-hoje");
    const atualiza = () => {
      const n = vencidas();
      const texto = conta(n, "problema a refazer", "problemas a refazer");
      document.querySelectorAll(".aviso-revisao").forEach((e) => e.remove());
      document.querySelector('.md-header__button[for="__drawer"]')?.classList.toggle("menu--aviso", n > 0);
      if (n) {
        links.forEach((a) => {
          const numero = cria("span", n, { class: "aviso-revisao", role: "img", "aria-label": texto, title: texto });
          (a.querySelector(".md-ellipsis") ?? a).append(numero);
        });
      }
      if (!inicio) return;
      const p = cria("p", "Para hoje: ");
      p.append(cria("a", texto, { href: "praticar/treino/#revisao" }));
      inicio.replaceChildren(p);
      inicio.hidden = !n;
    };
    document.addEventListener("progresso", atualiza);
    window.addEventListener("storage", atualiza);
    window.addEventListener("pageshow", (e) => e.persisted && atualiza());
    /* a aba pode ter ficado aberta de um dia para o outro */
    document.addEventListener("visibilitychange", atualiza);
    atualiza();
  }

  /* --- Trilha ---------------------------------------------------------------- */
  function montaTrilha() {
    const etapas = [...document.querySelectorAll(".trilha")];
    if (!etapas.length) return;

    const atualiza = () => {
      const estudados = new Set(Estudados.le());
      let proximo = null;
      let pendentes = 0;
      let pendente = null;
      etapas.forEach((etapa) => {
        const passos = [...etapa.querySelectorAll(".passo")];
        const completa = passos.every((x) => estudados.has(x.querySelector(".passo__estudado").dataset.topico));
        let lidos = 0;
        passos.forEach((passo) => {
          const caixa = passo.querySelector(".passo__estudado");
          caixa.checked = estudados.has(caixa.dataset.topico);
          lidos += caixa.checked;
          const problemas = [...passo.querySelectorAll(".problema__feito")];
          const feitos = problemas.filter((p) => p.checked).length;
          const resumo = passo.querySelector("summary");
          if (resumo) {
            const total = conta(problemas.length, "problema", "problemas");
            resumo.textContent = feitos ? `${total}, ${conta(feitos, "resolvido", "resolvidos")}` : total;
          }
          passo.classList.toggle("passo--feito", caixa.checked && feitos === problemas.length);
          if (!caixa.checked) proximo ??= passo;
          else if (feitos < problemas.length && !completa) {
            pendentes += problemas.length - feitos;
            pendente ??= passo;
          }
        });
        const problemas = etapa.querySelectorAll(".problema__feito");
        const feitos = etapa.querySelectorAll(".problema__feito:checked").length;
        etapa.querySelector(".trilha__progresso").hidden = false;
        etapa.querySelector("progress").value = (lidos + feitos) / (passos.length + problemas.length);
        etapa.querySelector(".trilha__conta").textContent =
          `${lidos} de ${passos.length} tópicos, ${feitos} de ${problemas.length} problemas`;
        etapa.querySelector(".trilha__todos").textContent =
          lidos === passos.length ? "Desmarcar os tópicos" : "Já domino esta etapa";
      });

      const caixa = document.getElementById("continuar");
      const linhas = [];
      const linha = (antes, texto, destino) => {
        const p = cria("p", antes);
        p.append(cria("a", texto, { href: destino }));
        linhas.push(p);
      };
      if (estudados.size) {
        if (proximo) linha("Próximo tópico: ", proximo.querySelector(".passo__titulo").textContent, `#${proximo.id}`);
        if (pendente) {
          linha("Dos tópicos já estudados: ", conta(pendentes, "problema a resolver", "problemas a resolver"), `#${pendente.id}`);
        }
      }
      if (vencidas()) linha("Para hoje: ", conta(vencidas(), "problema a refazer", "problemas a refazer"), "../treino/#revisao");
      caixa.replaceChildren(...linhas);
      caixa.hidden = !linhas.length;
    };

    document.addEventListener("change", (e) => {
      if (e.target.matches(".passo__estudado")) {
        const estudados = new Set(Estudados.le());
        if (e.target.checked) {
          estudados.add(e.target.dataset.topico);
          const problemas = e.target.closest(".passo").querySelector("details");
          if (problemas) problemas.open = true;
        } else estudados.delete(e.target.dataset.topico);
        Estudados.grava([...estudados]);
      }
      if (e.target.matches(".passo__estudado, .problema__feito")) atualiza();
    });
    etapas.forEach((etapa) => {
      etapa.querySelector(".trilha__todos").addEventListener("click", () => {
        const topicos = [...etapa.querySelectorAll(".passo__estudado")];
        const estudados = new Set(Estudados.le());
        const marca = topicos.some((t) => !estudados.has(t.dataset.topico));
        topicos.forEach((t) => (marca ? estudados.add(t.dataset.topico) : estudados.delete(t.dataset.topico)));
        Estudados.grava([...estudados]);
        atualiza();
      });
    });
    window.addEventListener("storage", atualiza);
    atualiza();
  }

  /* --- Meu treino -------------------------------------------------------------- */
  function montaTreino() {
    const banco = document.getElementById("banco");
    if (!banco) return;
    const problemas = new Map(
      [...banco.content.children].map((li) => [li.querySelector(".problema__feito").dataset.problema, li])
    );
    const desenha = (url, comAssunto) => {
      const li = problemas.get(url).cloneNode(true);
      li.querySelector(".problema__feito").remove(); /* aqui quem marca são os botões */
      li.classList.toggle("assunto-oculto", !comAssunto);
      if (comAssunto) {
        const tecnica = li.querySelector(".problema__tecnica");
        tecnica.textContent = `${li.dataset.capitulo}: ${tecnica.textContent}`;
      }
      return li;
    };

    /* saiu das listas do guia, mas segue na fila: sem isto, contaria no aviso e não daria para tirar */
    const desenhaAvulso = (url) => {
      const li = cria("li", "", { class: "problema" });
      li.append(/^https?:/.test(url) ? cria("a", url, { href: url }) : cria("span", url));
      return li;
    };

    const formulario = document.getElementById("sorteio");
    const aviso = document.getElementById("sorteio-aviso");
    const area = document.getElementById("sessao");
    const pedido = new URLSearchParams(location.search);
    ["assuntos", "nivel"].forEach((campo) => {
      const opcao = [...formulario.elements[campo].options].find((o) => o.value === pedido.get(campo));
      if (opcao) opcao.selected = true;
    });

    /* --- sorteio --- */
    const candidatos = () => {
      const { assuntos, nivel } = formulario.elements;
      const feitos = Resolvidos.le();
      const fila = Revisao.le();
      const estudados = new Set(Estudados.le());
      return [...problemas].filter(([url, { dataset: d }]) => {
        if (feitos.has(url) || fila[url]) return false;
        if (nivel.value && d.nivel !== nivel.value) return false;
        if (assuntos.value === "estudados") return d.paginas.split(" ").some((p) => estudados.has(p));
        return !assuntos.value || (d.etapa && Number(d.etapa) <= Number(assuntos.value));
      });
    };
    formulario.addEventListener("submit", (e) => {
      e.preventDefault();
      const { assuntos, quantos } = formulario.elements;
      if (assuntos.value === "estudados" && !Estudados.le().length) {
        aviso.innerHTML = 'Você ainda não marcou nenhum tópico como estudado na <a href="../trilhas/">trilha</a>.';
        return;
      }
      const possiveis = candidatos().map(([url]) => url);
      for (let i = possiveis.length - 1; i > 0; i--) {
        const j = Math.floor(Math.random() * (i + 1));
        [possiveis[i], possiveis[j]] = [possiveis[j], possiveis[i]];
      }
      const pedidos = Number(quantos.value);
      const escolhidos = possiveis.slice(0, pedidos);
      aviso.textContent = !escolhidos.length
        ? "Você já resolveu tudo com esses filtros. Escolha outro nível ou mais assuntos."
        : escolhidos.length < pedidos
          ? `Com esses filtros, só ${escolhidos.length === 1 ? "resta 1 problema" : `restam ${escolhidos.length} problemas`} por resolver.`
          : "";
      if (!escolhidos.length) return;
      escolhidos.sort((a, b) => problemas.get(a).dataset.nivel - problemas.get(b).dataset.nivel);
      Sessao.grava({ inicio: Date.now(), itens: escolhidos.map((url) => ({ url })) });
      mostraSessao();
    });

    /* --- sessão --- */
    const RESULTADOS = { sozinho: "Sozinho", ajuda: "Com ajuda", nao: "Não saiu" };
    const tempo = (ms) => {
      const s = Math.max(0, Math.floor(ms / 1000));
      const dois = (n) => String(n).padStart(2, "0");
      return `${Math.floor(s / 3600)}:${dois(Math.floor(s / 60) % 60)}:${dois(s % 60)}`;
    };
    const muda = (url, mudanca) => {
      const sessao = Sessao.le();
      Object.assign(sessao.itens.find((i) => i.url === url), mudanca);
      const completa = sessao.itens.every((i) => i.resultado);
      if (completa) sessao.fim ??= Date.now();
      else delete sessao.fim;
      Sessao.grava(sessao);
      mostraSessao();
    };
    const anota = (url, resultado) => {
      Resolvidos.marca(url, resultado !== "nao");
      if (resultado === "sozinho") tiraDaRevisao(url);
      else agenda(url, 0);
      muda(url, { resultado });
      mostraRevisao();
    };

    let relogio;
    function mostraSessao() {
      clearInterval(relogio);
      const sessao = Sessao.le();
      const itens = sessao?.itens.filter((i) => problemas.has(i.url)) ?? [];
      area.hidden = !itens.length;
      if (!itens.length) return area.replaceChildren();

      const topo = cria("p", "", { class: "sessao__topo" });
      const cronometro = cria("span", "", { class: "sessao__tempo", role: "timer" });
      const marcaTempo = () => (cronometro.textContent = tempo((sessao.fim ?? Date.now()) - sessao.inicio));
      marcaTempo();
      if (!sessao.fim) relogio = setInterval(marcaTempo, 1000);
      const sugerido = itens.reduce((soma, i) => soma + MINUTOS[problemas.get(i.url).dataset.nivel], 0);
      const horas = `${Math.floor(sugerido / 60) ? `${Math.floor(sugerido / 60)} h` : ""}${sugerido % 60 ? ` ${sugerido % 60} min` : ""}`.trim();
      const quantos = (r) => itens.filter((i) => i.resultado === r).length;
      topo.append(
        cronometro,
        cria("span", sessao.fim
          ? `Treino concluído: ${quantos("sozinho")} sem ajuda, ${quantos("ajuda")} com ajuda, ${quantos("nao")} sem solução.`
          : `Tempo sugerido: ${horas}`),
        botao(sessao.fim ? "Fechar" : "Encerrar treino", () => {
          Sessao.grava(null);
          mostraSessao();
        })
      );

      const lista = cria("ul", "", { class: "problemas" });
      itens.forEach(({ url, resultado, visto }) => {
        const li = desenha(url, visto || resultado);
        const acoes = cria("div", "", { class: "problema__acoes" });
        Object.entries(RESULTADOS).forEach(([valor, texto]) => {
          const b = botao(texto, () => anota(url, valor));
          b.setAttribute("aria-pressed", resultado === valor);
          acoes.append(b);
        });
        if (!visto && !resultado) acoes.append(botao("Ver assunto", () => muda(url, { visto: true })));
        if (resultado && resultado !== "sozinho") {
          acoes.append(cria("span", "Entrou na fila de revisão.", { class: "problema__quando" }));
        }
        li.append(acoes);
        lista.append(li);
      });
      area.replaceChildren(topo, lista);
    }

    /* --- revisão --- */
    function mostraRevisao() {
      const alvo = document.getElementById("revisao-lista");
      const fila = Object.entries(Revisao.le()).sort((a, b) => a[1].quando - b[1].quando);
      if (!fila.length) return alvo.replaceChildren(cria("p", "Nenhum problema na fila."));
      const lista = cria("ul", "", { class: "problemas" });
      fila.forEach(([url, { passo, quando }]) => {
        const li = problemas.has(url) ? desenha(url, false) : desenhaAvulso(url);
        const acoes = cria("div", "", { class: "problema__acoes" });
        if (quando <= Date.now()) {
          acoes.append(
            botao("Refiz sem ajuda", () => {
              Resolvidos.marca(url, true);
              if (passo + 1 < INTERVALOS.length) agenda(url, passo + 1);
              else tiraDaRevisao(url);
              mostraRevisao();
            }),
            botao("Ainda travei", () => {
              agenda(url, 0);
              mostraRevisao();
            })
          );
        } else acoes.append(cria("span", `Refazer em ${data(quando)}`, { class: "problema__quando" }));
        acoes.append(botao("Tirar da fila", () => {
          tiraDaRevisao(url);
          mostraRevisao();
        }));
        li.append(acoes);
        lista.append(li);
      });
      const hoje = vencidas();
      alvo.className = "revisao";
      alvo.replaceChildren(
        cria("p", hoje ? `${conta(hoje, "problema", "problemas")} para refazer hoje.` : "Nada para refazer hoje."),
        lista
      );
    }

    /* --- cópia do progresso --- */
    const copia = document.getElementById("copia");
    const situacao = cria("span", "", { role: "status" });
    const arquivo = cria("input", "", { type: "file", accept: ".json,application/json", hidden: "" });
    copia.append(
      botao("Baixar cópia", () => {
        const conteudo = { guia: "utfpr", resolvidos: [...Resolvidos.le()], estudados: Estudados.le(), revisao: Revisao.le() };
        const url = URL.createObjectURL(new Blob([JSON.stringify(conteudo, null, 1)], { type: "application/json" }));
        cria("a", "", { href: url, download: "progresso-guia-utfpr.json" }).click();
        setTimeout(() => URL.revokeObjectURL(url), 10000);
      }),
      botao("Restaurar de um arquivo", () => arquivo.click()),
      arquivo,
      situacao
    );
    arquivo.addEventListener("change", async () => {
      const [escolhido] = arquivo.files;
      if (!escolhido) return;
      try {
        const c = JSON.parse(await escolhido.text());
        if (c.guia !== "utfpr") throw new Error();
        const textos = (lista) => (Array.isArray(lista) ? lista.filter((x) => typeof x === "string") : []);
        const novas = Object.entries(c.revisao ?? {}).filter(
          ([, r]) => INTERVALOS[r?.passo] && Number.isFinite(r.quando)
        );
        Resolvidos.grava(new Set([...Resolvidos.le(), ...textos(c.resolvidos)]));
        Estudados.grava([...new Set([...Estudados.le(), ...textos(c.estudados)])]);
        Revisao.grava({ ...Object.fromEntries(novas), ...Revisao.le() });
        situacao.textContent = `Progresso restaurado: ${conta(Resolvidos.le().size, "problema resolvido", "problemas resolvidos")} e ${conta(Estudados.le().length, "tópico estudado", "tópicos estudados")}.`;
        mostraRevisao();
      } catch {
        situacao.textContent = "Este arquivo não é uma cópia do progresso do guia. Escolha o arquivo progresso-guia-utfpr.json.";
      }
      arquivo.value = "";
    });

    window.addEventListener("storage", mostraRevisao);
    mostraSessao();
    mostraRevisao();
  }

  document.addEventListener("DOMContentLoaded", () => {
    ofereceRevisao();
    avisaRevisao();
    montaTrilha();
    montaTreino();
  });
})();
