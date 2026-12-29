/* Tudo o que depende do Firebase fica aqui. Para trocar de servidor, basta outro
   módulo com a mesma função conecta(); conta.js não muda. */
const SDK = "https://www.gstatic.com/firebasejs/13.5.1";

export async function conecta(config) {
  const [{ initializeApp }, A, F] = await Promise.all([
    import(`${SDK}/firebase-app.js`),
    import(`${SDK}/firebase-auth.js`),
    import(`${SDK}/firebase-firestore-lite.js`),
  ]);
  const app = initializeApp(config);
  const auth = A.getAuth(app);
  const banco = F.getFirestore(app);
  auth.languageCode = "pt-BR";
  const documento = (uid) => F.doc(banco, "progresso", uid);
  const pessoa = (u) => u && { uid: u.uid, nome: u.displayName, email: u.email };

  return {
    /* {uid, nome, email} de quem está conectado, ou null */
    async usuario() {
      await auth.authStateReady();
      return pessoa(auth.currentUser);
    },
    /* Abre a janela do Google; devolve null se a pessoa desistir. */
    async entra() {
      try {
        return pessoa((await A.signInWithPopup(auth, new A.GoogleAuthProvider())).user);
      } catch (erro) {
        if (["auth/popup-closed-by-user", "auth/cancelled-popup-request"].includes(erro.code)) return null;
        throw erro;
      }
    },
    sai: () => A.signOut(auth),
    /* Lê o progresso (null se não há) e grava o que `muda` devolver, sem que outro
       aparelho grave no meio. `muda` devolve null para não gravar nada. */
    troca: (uid, muda) =>
      F.runTransaction(banco, async (t) => {
        const atual = await t.get(documento(uid));
        const novo = muda(atual.exists() ? atual.data() : null);
        if (novo) t.set(documento(uid), { ...novo, atualizado: F.serverTimestamp() });
      }),
    /* Apaga os dados e a conta. O Firebase exige um login recente para isso.
       Devolve false se a pessoa desistir. */
    async exclui() {
      const usuario = auth.currentUser;
      try {
        await A.reauthenticateWithPopup(usuario, new A.GoogleAuthProvider());
      } catch (erro) {
        if (["auth/popup-closed-by-user", "auth/cancelled-popup-request"].includes(erro.code)) return false;
        throw erro;
      }
      await F.deleteDoc(documento(usuario.uid));
      await A.deleteUser(usuario);
      return true;
    },
  };
}
