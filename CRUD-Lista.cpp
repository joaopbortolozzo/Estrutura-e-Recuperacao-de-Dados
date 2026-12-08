#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct dados{
    char marca[20];
    char modelo[20];
    int anoFabricacao;
    char cor[20];
    int chassi;
};

struct elementos {
    dados cadastro;
    struct elementos* ant;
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

dados lerDados(void){
    dados d;

    printf("Marca: ");
    scanf("%s", d.marca);

    printf("Ano de Fabricacao: ");
    scanf("%d", &d.anoFabricacao);

    printf("Modelo: ");
    scanf("%s", d.modelo);

    printf("Cor: ");
    scanf("%s", d.cor);

    printf("Chassi: ");
    scanf("%d", &d.chassi);

    return d;
}

int inserirDadosLista(descritor * desc, dados d){

    Elem*novo;
    novo = (Elem*)malloc(sizeof(Elem));

    novo->cadastro = d;
    novo->prox = NULL;
    novo->ant = NULL;

    if(desc->tamanho == 0){
        desc->inicio=novo;
        desc->fim=novo;
    }
    else
    {
        novo->ant = desc->fim;
        desc->fim->prox=novo;
        desc->fim = novo;
    }
    (desc->tamanho)++;

    return 1;
}

int inserirDadosInicioLista(descritor *desc, dados d){
    Elem* novo;
    novo = (Elem*)malloc(sizeof(Elem));

    novo->cadastro=d;
    novo->prox = NULL;
    novo->ant = NULL;

    if(desc->tamanho == 0){
        desc->inicio=novo;
        desc->fim=novo;
    }
    else{
        novo->prox = desc->inicio;
        desc->inicio->ant= novo;
        desc->inicio=novo;
    }
    (desc->tamanho)++;

    return 1;
}

int inserirDadosMeioLista(descritor *desc, int pos, dados d){
    Elem* novo;
    novo = (Elem*)malloc(sizeof(Elem));

    novo->cadastro=d;
    novo->prox = NULL;
    novo->ant = NULL;

    Elem* auxPos;
    auxPos = (Elem*)malloc(sizeof(Elem));

    if(desc->tamanho == 0)
    {
        desc->inicio = novo;
        desc->fim = novo;
        (desc->tamanho)++;
    }
    else{
        if(pos == 0)
        {
        inserirDadosInicioLista(desc, d);
    }
        if(pos = desc->tamanho){
            inserirDadosLista(desc, d);
        }
        else{
            
        }
}   
    


}

dados removerLista(descritor* desc){
    Elem* elementoremovido;

    dados d;
    strcpy_s(d.marca, "");
    strcpy_s(d.modelo, "");
    d.anoFabricacao = -1;
    strcpy_s(d.cor, "");
    d.chassi = -1;

    if(desc-> tamanho == 0){
        return d;
    }

    //Guarda o elemento removido
    elementoremovido = desc->inicio;
    d = elementoremovido->cadastro;
    desc->inicio = elementoremovido->prox;
    free(elementoremovido);
    (desc->tamanho)--;

    if(desc->tamanho == 0){
        desc->inicio=NULL;
        desc->fim=NULL;
    }
    else{
        desc->inicio->ant = NULL;
    }

    return d;
    
}

dados removerFimLista(descritor* desc){
    Elem* elementoremovido;

    dados d;
    strcpy_s(d.marca, "");
    strcpy_s(d.modelo, "");
    d.anoFabricacao = -1;
    strcpy_s(d.cor, "");
    d.chassi = -1;

    if(desc-> tamanho == 0){
        return d;
    }

    elementoremovido = desc->fim;
    d = elementoremovido->cadastro;
    desc->fim = elementoremovido->ant;
    free(elementoremovido);
    (desc->tamanho)--;

    if(desc->tamanho == 0){
        desc->inicio=NULL;
        desc->fim=NULL;
    }
    else{
        desc->fim->prox = NULL;
    }

    return d;
    
}

int listarLista(descritor* f){
    Elem* pos;
    int cont = 0;

    pos = f->inicio;

    while(cont < f->tamanho){
        printf("MARCA: %s\t", pos->cadastro.marca);
        printf("MODELO: %s\t", pos->cadastro.modelo);
        printf("ANO DE FABRICACAO: %d\t", pos->cadastro.anoFabricacao);
        printf("COR: %s\t", pos->cadastro.cor);
        printf("CHASSI: %d\n", pos->cadastro.chassi);

        pos = pos->prox;
        cont++;
    }
    return cont;
}

int main(){
    descritor* lista;
    lista = criar();

    printf("Veiculo 1 \n");
    inserirDadosLista(lista, lerDados());

    printf("Veiculo 2 \n");
    inserirDadosLista(lista, lerDados());

    printf("Veiculo 3 \n");
    inserirDadosInicioLista(lista, lerDados());

    printf("\nLISTAGEM\n");
    listarLista(lista);

    return 0;
}

int listarCOR(descritor* f, char* corProcurada){
    Elem* pos;
    int cont = 0;
    int achou = 0;

    pos = f->inicio;

    while(cont < f->tamanho){
        if(strcmp(pos->cadastro.cor, corProcurada) == 0){
            printf("MARCA: %s\t", pos->cadastro.marca);
            printf("MODELO: %s\t", pos->cadastro.modelo);
            printf("ANO DE FABRICACAO: %d\t", pos->cadastro.anoFabricacao);
            printf("COR: %s\t", pos->cadastro.cor);
            printf("CHASSI %d\n", pos->cadastro.chassi);

            achou++;
        }
        pos = pos->prox;
        cont++;
    }
    return achou;
}

int listarMARCA(descritor* f, char* marcaProcurada){
    Elem* pos;
    int cont = 0;
    int achou = 0;

    pos = f->inicio;

    while(cont < f->tamanho){
        if(strcmp(pos->cadastro.marca, marcaProcurada) == 0){
            printf("MARCA: %s\t", pos->cadastro.marca);
            printf("MODELO: %s\t", pos->cadastro.modelo);
            printf("ANO DE FABRICACAO: %d\t", pos->cadastro.anoFabricacao);
            printf("COR: %s\t", pos->cadastro.cor);
            printf("CHASSI %d\n", pos->cadastro.chassi);

            achou++;
        }
        pos = pos->prox;
        cont++;
    }
    return achou;
}

int listarMODELO(descritor* f, char* modeloProcurado){
    Elem* pos;
    int cont = 0;
    int achou = 0;

    pos = f->inicio;

    while(cont < f->tamanho){
        if(strcmp(pos->cadastro.modelo, modeloProcurado) == 0){
            printf("MARCA: %s\t", pos->cadastro.marca);
            printf("MODELO: %s\t", pos->cadastro.modelo);
            printf("ANO DE FABRICACAO: %d\t", pos->cadastro.anoFabricacao);
            printf("COR: %s\t", pos->cadastro.cor);
            printf("CHASSI %d\n", pos->cadastro.chassi);

            achou++;
        }
        pos = pos->prox;
        cont++;
    }
    return achou;
}

int listarANOFABRICACAO(descritor* f, int anoInicial, int anoFinal){
    Elem* pos;
    int cont = 0;
    int achou = 0;

    pos = f->inicio;

    while(cont < f->tamanho){
        if(pos->cadastro.anoFabricacao >= anoInicial && pos->cadastro.anoFabricacao <= anoFinal){
            printf("MARCA: %s\t", pos->cadastro.marca);
            printf("MODELO: %s\t", pos->cadastro.modelo);
            printf("ANO DE FABRICACAO: %d\t", pos->cadastro.anoFabricacao);
            printf("COR: %s\t", pos->cadastro.cor);
            printf("CHASSI %d\n", pos->cadastro.chassi);

            achou++;
        }
        pos = pos->prox;
        cont++;
    }
    return achou;
}