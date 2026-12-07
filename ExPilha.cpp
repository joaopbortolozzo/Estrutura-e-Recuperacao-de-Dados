struct dados
{
    char nome[50];
    int idade;
};

struct elemento
{
    dados cadastro;
    struct elemento* prox;
};

typedef struct elemento Elem;

struct Descritor
{
    Elem* inicio;
    int tamanho;
    Elem* fim;
};

Descritor* criar(void)
{
    Descritor* descritor;
    descritor = (Descritor*)malloc(sizeof(Descritor));
    descritor->inicio = NULL;
    descritor->tamanho = 0;
    descritor->fim = NULL;

    return descritor;
}

int inserirPilha(Descritor* desc, dados d)
{
    Elem* novo;
    novo = (Elem*)malloc(sizeof(Elem));

    novo->cadastro = d;
    novo->prox = NULL;

    if (desc->tamanho == 0)
    {
        desc->inicio = novo;
        desc->fim = novo;
    }
    else
    {
        novo->prox = desc->inicio;
        desc->inicio = novo;
    }

    (desc->tamanho)++;

    return 1;
}

dados removerPilha(Descritor* desc)
{
    Elem* elementoremovido;

    dados d;
    strcpy_s(d.nome, "");

    d.idade = -1;

    if (desc->tamanho == 0)
    {
        return d;
    }

    elementoremovido = desc->inicio;
    d = elementoremovido->cadastro;
    desc->inicio = elementoremovido->prox;
    free(elementoremovido);
    (desc->tamanho)--;

    return d;
}

void passarPilha(Descritor* A, Descritor* B)
{
    dados aux;

    while (A->tamanho != 0)
    {
        aux = removerPilha(A);
        inserirPilha(B, aux);
    }
}

void listarPilha(Descritor* Pilha)
{
    Descritor* aux_PILHA = criar();

    dados aux;

    while (Pilha->tamanho != 0)
    {
        aux = removerPilha(Pilha);
        printf("\nNOME: %s", aux.nome);
        printf("\nIDADE: %d", aux.idade);
        inserirPilha(aux_PILHA, aux);
    }

    while (aux_PILHA->tamanho != 0)
    {
        aux = removerPilha(aux_PILHA);
        inserirPilha(Pilha, aux);
    }

    free(aux_PILHA);
}

void consultarPilha(Descritor* Pilha, char nomeprocurado[])
{
    Descritor* auxPILHA = criar();
    dados aux;
    int achou = 0;

    while (Pilha->tamanho != 0)
    {
        aux = removerPilha(Pilha);

        if (strcmp(nomeprocurado, aux.nome) == 0)
        {
            printf("\nNome: %s", aux.nome);
            printf("\nIdade: %d", aux.idade);
            achou = 1;
        }

        inserirPilha(auxPILHA, aux);
    }

    while (auxPILHA->tamanho != 0)
    {
        aux = removerPilha(auxPILHA);
        inserirPilha(Pilha, aux);
    }

    if (achou == 0)
    {
        printf("\nNome não encontrado!");
    }

    free(auxPILHA);
}

void passarMaiores(Descritor* A, Descritor* B)
{
    Descritor* auxPILHA = criar();
    dados aux;

    while (A->tamanho != 0)
    {
        aux = removerPilha(A);

        if (aux.idade >= 18)
        {
            inserirPilha(B, aux);
        }

        inserirPilha(auxPILHA, aux);
    }

    while (auxPILHA->tamanho != 0)
    {
        aux = removerPilha(auxPILHA);
        inserirPilha(A, aux);
    }

    free(auxPILHA);
}