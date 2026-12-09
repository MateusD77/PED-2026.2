#include "obra.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int titulo_valido(const char *titulo)
{
    return titulo != NULL && titulo[0] != '\0' && strlen(titulo) < TAM_TITULO;
}

static int tipo_valido(TipoObra tipo)
{
    return tipo == TIPO_FILME || tipo == TIPO_SERIADO;
}

static NoObra *buscar_no(const ListaObras *l, const char *titulo)
{
    if (l == NULL || !titulo_valido(titulo))
        return NULL;
    for (NoObra *no = l->inicio; no != NULL; no = no->prox)
        if (strcmp(no->dado.titulo, titulo) == 0)
            return no;
    return NULL;
}

static void imprimir_obra(const Obra *o)
{
    printf("%s | %s | genero %d | %d min\n",
           o->titulo, o->tipo == TIPO_FILME ? "Filme" : "Seriado",
           o->codigo_genero, o->duracao);
}

void obra_criar(ListaObras *l)
{
    if (l != NULL) {
        l->inicio = NULL;
        l->fim = NULL;
        l->qtd = 0;
    }
}

ResultadoObra obra_inserir(ListaObras *l, const char *titulo, TipoObra tipo,
                           int codigo_genero, int duracao)
{
    if (l == NULL || !titulo_valido(titulo) || !tipo_valido(tipo) ||
        codigo_genero < 1 || duracao < 1)
        return OBRA_ERRO_PARAMETRO;
    if (buscar_no(l, titulo) != NULL)
        return OBRA_ERRO_DUPLICADA;
    if (l->qtd == INT_MAX)
        return OBRA_ERRO_MEMORIA;

    NoObra *novo = malloc(sizeof *novo);
    if (novo == NULL)
        return OBRA_ERRO_MEMORIA;
    strcpy(novo->dado.titulo, titulo);
    novo->dado.tipo = tipo;
    novo->dado.codigo_genero = codigo_genero;
    novo->dado.duracao = duracao;
    novo->prox = NULL;

    /* A busca da duplicata foi linear, mas encadear no fim e O(1). */
    if (l->fim == NULL)
        l->inicio = novo;
    else
        l->fim->prox = novo;
    l->fim = novo;
    ++l->qtd;
    return OBRA_OK;
}

const Obra *obra_buscar_por_titulo(const ListaObras *l, const char *titulo)
{
    NoObra *no = buscar_no(l, titulo);
    return no == NULL ? NULL : &no->dado;
}

ResultadoObra obra_atualizar(ListaObras *l, const char *titulo, TipoObra novo_tipo,
                             int novo_codigo_genero, int nova_duracao)
{
    if (l == NULL || !titulo_valido(titulo) || !tipo_valido(novo_tipo) ||
        novo_codigo_genero < 1 || nova_duracao < 1)
        return OBRA_ERRO_PARAMETRO;
    if (obra_vazia(l))
        return OBRA_ERRO_VAZIA;
    NoObra *no = buscar_no(l, titulo);
    if (no == NULL)
        return OBRA_ERRO_NAO_ENCONTRADA;

    no->dado.tipo = novo_tipo;
    no->dado.codigo_genero = novo_codigo_genero;
    no->dado.duracao = nova_duracao;
    return OBRA_OK;
}

ResultadoObra obra_remover(ListaObras *l, const char *titulo)
{
    if (l == NULL || !titulo_valido(titulo))
        return OBRA_ERRO_PARAMETRO;
    if (obra_vazia(l))
        return OBRA_ERRO_VAZIA;

    NoObra *anterior = NULL;
    NoObra *atual = l->inicio;
    while (atual != NULL && strcmp(atual->dado.titulo, titulo) != 0) {
        anterior = atual;
        atual = atual->prox;
    }
    if (atual == NULL)
        return OBRA_ERRO_NAO_ENCONTRADA;

    if (anterior == NULL)
        l->inicio = atual->prox;
    else
        anterior->prox = atual->prox;
    if (l->fim == atual)
        l->fim = anterior;
    free(atual);
    --l->qtd;
    return OBRA_OK;
}

int obra_listar_todas(const ListaObras *l)
{
    if (obra_vazia(l))
        return 0;
    int total = 0;
    for (const NoObra *no = l->inicio; no != NULL; no = no->prox) {
        imprimir_obra(&no->dado);
        ++total;
    }
    return total;
}

int obra_listar_por_genero(const ListaObras *l, int codigo_genero)
{
    if (l == NULL || codigo_genero < 1)
        return 0;
    int total = 0;
    for (const NoObra *no = l->inicio; no != NULL; no = no->prox) {
        if (no->dado.codigo_genero == codigo_genero) {
            imprimir_obra(&no->dado);
            ++total;
        }
    }
    return total;
}

int obra_listar_por_tipo(const ListaObras *l, TipoObra tipo)
{
    if (l == NULL || !tipo_valido(tipo))
        return 0;
    int total = 0;
    for (const NoObra *no = l->inicio; no != NULL; no = no->prox) {
        if (no->dado.tipo == tipo) {
            imprimir_obra(&no->dado);
            ++total;
        }
    }
    return total;
}

int obra_contar_por_genero(const ListaObras *l, int codigo_genero)
{
    if (l == NULL || codigo_genero < 1)
        return 0;
    int total = 0;
    for (const NoObra *no = l->inicio; no != NULL; no = no->prox)
        if (no->dado.codigo_genero == codigo_genero)
            ++total;
    return total;
}

int obra_quantidade(const ListaObras *l)
{
    return l == NULL ? 0 : l->qtd;
}

int obra_vazia(const ListaObras *l)
{
    return obra_quantidade(l) == 0;
}

void obra_destruir(ListaObras *l)
{
    if (l == NULL)
        return;
    NoObra *atual = l->inicio;
    while (atual != NULL) {
        NoObra *proximo = atual->prox;
        free(atual);
        atual = proximo;
    }
    obra_criar(l);
}
