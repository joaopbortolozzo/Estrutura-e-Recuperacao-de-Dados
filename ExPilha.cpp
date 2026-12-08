#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct dados
{
    char nome[50];
    int agencia;
    int conta;
    char cpf[15];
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
    Descritor* desc;
    desc = (Descritor*)malloc(sizeof(Descritor));
    desc->inicio = NULL;
    desc->tamanho = 0;

    return desc;
}

int inserirPilha(Descritor *desc, dados d){
    Elem* novo;
    novo = (Elem*)malloc(sizeof(Elem));

    novo->cadastro = d;
    novo->prox = NULL;

    if(desc->tamanho == 0){
        desc->inicio=novo;
    }
    else{
        novo->prox = desc->inicio;
        desc->inicio = novo;
    }
    (desc->tamanho)++;
    return 1;
    
}

dados removerPilha(Descritor *desc){
    Elem* elementoremovido;

    dados d;
    strcpy_s(d.nome, "");
    d.agencia = -1;
    d.conta = -1;
    strcpy_s(d.cpf, "");

    if(desc->tamanho == 0){
        return d;
    }

    elementoremovido = desc->inicio;
    d = elementoremovido->cadastro;
    desc->inicio = elementoremovido->prox;
    free(elementoremovido);
    (desc->tamanho)--;
    return d;

}