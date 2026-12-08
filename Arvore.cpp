#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <string.h>

#include <iostream>
#include <string>

struct dados
{
    char NOME[50];
    int IDADE;
};

struct elemento
{
    dados cadastro;
    struct elemento* proxMAIORIGUAL;
    struct elemento* proxMENOR;
};

typedef struct elemento Elem;

struct Descritor
{
    Elem* inicio;
    int numeroelementos;
};

Descritor* arvore;

Descritor* criar(void) {

    Descritor* descritor;
    descritor = (Descritor*)malloc(sizeof(Descritor));
    descritor->inicio = NULL;
    descritor->numeroelementos = 0;

    return descritor;
}

Elem* buscarNOLIVRE(Elem* e, int ID)
{
    Elem* result;

    result = e;

    if (result != NULL)
    {
        printf("\n%s | %3d", e->cadastro.NOME, e->cadastro.IDADE);

        //VERIFICA IDADE MAIORIGUAL
        if (ID > result->cadastro.IDADE)
        {
            printf("\nMAIORIGUAL: %s | %3d", e->cadastro.NOME, e->cadastro.IDADE);
            if (result->proxMAIORIGUAL == NULL)
            {
                printf("\nSELECIONOU NOh MAIORIGUAL");
                return result;
            }
            else
            {
                result = buscarNOLIVRE(result->proxMAIORIGUAL, ID);
            }
        }
        else
            //VERIFICA IDADE MENOR
            if (ID < result->cadastro.IDADE)
            {
                printf("\nMENOR: %s | %3d", e->cadastro.NOME, e->cadastro.IDADE);
                if (result->proxMENOR == NULL)
                {
                    printf("\nSELECIONOU NOh MENOR");
                    return result;
                }
                else
                {
                    result = buscarNOLIVRE(result->proxMENOR, ID);
                }
            }
    }
    else
    {
        printf("\nELEMENTO NULL");
    }

    return result;
}

int inserirARVORE(Descritor* descritor, dados d)
{

    Elem* novo;
    novo = (Elem*)malloc(sizeof(Elem));
    novo->cadastro = d;
    novo->proxMAIORIGUAL = NULL;
    novo->proxMENOR = NULL;

    Elem* pontoCadastro;

    //Caso 1 - ARVORE vazia
    if (descritor->numeroelementos == 0)
    {
        descritor->inicio = novo;
    }
    else
    {
        pontoCadastro = buscarNOLIVRE(descritor->inicio, d.IDADE);
        if (pontoCadastro != NULL)
        {
            if ((d.IDADE > pontoCadastro->cadastro.IDADE) && (pontoCadastro->proxMAIORIGUAL == NULL))
            {
                printf("\n  CADASTROU NO NOh MAIORIGUAL");
                pontoCadastro->proxMAIORIGUAL = novo;
            }
            else
            {
                if ((d.IDADE < pontoCadastro->cadastro.IDADE) && (pontoCadastro->proxMENOR == NULL))
                {
                    printf("\n  CADASTROU NO NOh MENOR");
                    pontoCadastro->proxMENOR = novo;
                }
                else
                    return 0;
            }
        }
        else
            return 0;
    }

    (descritor->numeroelementos)++;
    return 1;
}

void listarArvore(Elem* e)
{
    if (e != NULL)
    {
        if (e->proxMAIORIGUAL != NULL)
        {
            printf("\n%s | %3d  -  MAIOR: %s | %3d", e->cadastro.NOME, e->cadastro.IDADE, e->proxMAIORIGUAL->cadastro.NOME, e->proxMAIORIGUAL->cadastro.IDADE);
            listarArvore(e->proxMAIORIGUAL);
        }
        else
            printf("\n%s | %3d  -  MAIOR: NULL", e->cadastro.NOME, e->cadastro.IDADE);

        if (e->proxMENOR != NULL)
        {
            printf("\n%s | %3d  -  MENOR: %s | %3d", e->cadastro.NOME, e->cadastro.IDADE, e->proxMENOR->cadastro.NOME, e->proxMENOR->cadastro.IDADE);
            listarArvore(e->proxMENOR);
        }
        else
            printf("\n%s | %3d  -  MENOR: NULL", e->cadastro.NOME, e->cadastro.IDADE);
    }
}