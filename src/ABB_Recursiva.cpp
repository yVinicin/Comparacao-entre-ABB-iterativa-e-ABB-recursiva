// Nó da Árvore Binária de Busca (ABB).
#ifndef NO_STRUCT
#define NO_STRUCT
struct No {
    int chave;
    No* esquerdo;
    No* direito;

    explicit No(int valor) : chave(valor), esquerdo(nullptr), direito(nullptr) {}
};
#endif

No* inserirRecursivo(No* raiz, int chave, long long& comparacoes) {
    if (raiz == nullptr) {
        return new No(chave);
    }

    comparacoes++;
    if (chave < raiz->chave) {
        raiz->esquerdo = inserirRecursivo(raiz->esquerdo, chave, comparacoes);
    } else {
        comparacoes++;
        if (chave > raiz->chave) {
            raiz->direito = inserirRecursivo(raiz->direito, chave, comparacoes);
        }
    }

    return raiz;
}

bool buscarRecursivo(No* raiz, int chave, long long& comparacoes) {
    if (raiz == nullptr) {
        return false;
    }

    comparacoes++;
    if (chave < raiz->chave) {
        return buscarRecursivo(raiz->esquerdo, chave, comparacoes);
    }

    comparacoes++;
    if (chave > raiz->chave) {
        return buscarRecursivo(raiz->direito, chave, comparacoes);
    }

    return true;
}
