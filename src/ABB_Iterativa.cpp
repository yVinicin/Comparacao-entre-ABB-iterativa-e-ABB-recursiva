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

No* inserirIterativo(No* raiz, int chave, long long& comparacoes) {
    if (raiz == nullptr) {
        return new No(chave);
    }

    No* atual = raiz;
    No* pai = nullptr;
    bool foiEsquerda = false;

    while (atual != nullptr) {
        pai = atual;

        comparacoes++;
        if (chave < atual->chave) {
            foiEsquerda = true;
            atual = atual->esquerdo;
        } else {
            comparacoes++;
            if (chave > atual->chave) {
                foiEsquerda = false;
                atual = atual->direito;
            } else {
                return raiz;
            }
        }
    }

    No* novo = new No(chave);
    if (foiEsquerda) {
        pai->esquerdo = novo;
    } else {
        pai->direito = novo;
    }

    return raiz;
}

bool buscarIterativo(No* raiz, int chave, long long& comparacoes) {
    No* atual = raiz;

    while (atual != nullptr) {
        comparacoes++;
        if (chave < atual->chave) {
            atual = atual->esquerdo;
        } else {
            comparacoes++;
            if (chave > atual->chave) {
                atual = atual->direito;
            } else {
                return true;
            }
        }
    }

    return false;
}
