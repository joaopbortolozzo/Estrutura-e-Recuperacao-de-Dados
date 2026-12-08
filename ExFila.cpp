#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct dados{
    char nome[50];
    int agencia;
    int conta;
    char cpf[15];
};

struct elementos{
    dados cadastro;
    struct elementos* prox;
};

typedef struct elementos Elem;

struct descritor{
    Elem* inicio;
    int tamanho;
    Elem* fim;
};

descritor* criar(void)
{
    descritor* desc;
    desc = (descritor*)malloc(sizeof(descritor));
    desc->inicio = NULL;
    desc->tamanho = 0;
    desc->fim = NULL;

    return desc;
}

int inserirFila(descritor* desc, dados d)
{
    Elem * novo;
    novo = (Elem*)malloc(sizeof(Elem));

    novo->cadastro=d;
    novo->prox = NULL;

    if(desc->tamanho == 0)
    {
        desc->inicio=novo;
        desc->fim=novo;
    }
    else{
        desc->fim->prox = novo;
        desc->fim = novo;
    }
    (desc->tamanho)++;
    return 1;
}

dados removerFila(descritor *desc)
{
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

    if(desc->tamanho == 0){
    desc->inicio = NULL;
    desc->fim = NULL;
    }

    return d;
}

int listarFila(descritor *f)
{
    Elem*pos;
    int cont = 0;

    pos = f->inicio;

    while(cont < f-> tamanho){
        printf("NOME: %s\t", pos->cadastro.nome);
        printf("AGENCIA: %d\t", pos->cadastro.agencia);
        printf("CONTA: %d\t", pos->cadastro.conta);
        printf("CPF: %s\n", pos->cadastro.cpf);

        pos = pos->prox;
        cont++;
    }
    return cont;
}

int consultarCPF(descritor *f, char* cpfProcurado){

    Elem*pos;
    int achou = 0;
    int cont = 0;

    pos = f->inicio;

    while(cont < f-> tamanho){
        if(strcmp(pos->cadastro.cpf, cpfProcurado) == 0){
        printf("NOME: %s\t", pos->cadastro.nome);
        printf("AGENCIA: %d\t", pos->cadastro.agencia);
        printf("CONTA: %d\t", pos->cadastro.conta);
        printf("CPF: %s\n", pos->cadastro.cpf);

        achou++;
        break;
        }
        pos = pos->prox;
        cont++;
    }
        return achou;

}

dados removerPorCPF(descritor *f, char* cpfProcurado)
{
    Elem* pos = f->inicio;
    Elem* ant = NULL;
    int cont = 0;
    
    dados d;
    strcpy_s(d.nome, "");
    d.agencia = -1;
    d.conta = -1;
    strcpy_s(d.cpf, "");

    
    while(cont < f-> tamanho){
        if(strcmp(pos->cadastro.cpf, cpfProcurado) == 0){
            d = pos->cadastro;              

            if(ant == NULL){               
                f->inicio = pos->prox;
            }
            else{                          
                ant->prox = pos->prox;
            }

            if(pos == f->fim){              
                f->fim = ant;
            }

            free(pos);                     
            (f->tamanho)--;
            break;
        }
        ant = pos;                         
        pos = pos->prox;
        cont++;
    }
    return d;
    
}