#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct dados{
    char nome[50];
    int idade;
};

struct elementos{
    dados cadastro;
    struct elementos* ant;
    struct elementos* prox;
};

typedef struct elementos Elem;

