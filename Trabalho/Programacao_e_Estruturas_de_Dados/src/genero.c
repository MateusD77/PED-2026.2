#include "genero.h"

#include <limits.h>
#include <stdio.h>
#include <string.h>

/* Dobra maiusculas ASCII e as letras acentuadas do portugues em UTF-8.
 * A comparacao continua sensivel aos acentos: "Ação" nao e "Acao". */
static unsigned int letra_minuscula(const unsigned char **texto)
{
    unsigned int c = **texto;
    if (c == 0)
        return 0;
    ++*texto;
    if (c == 0xC3) {
        unsigned int seguinte = **texto;
        if (seguinte >= 0x80 && seguinte <= 0xBF) {
            ++*texto;
            if (seguinte <= 0x9E && seguinte != 0x97)
                seguinte += 0x20;
            return 0xC300u + seguinte;
        }
    }
    return c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c;
}

static int nomes_iguais(const char *a, const char *b)
{
    const unsigned char *pa = (const unsigned char *)a;
    const unsigned char *pb = (const unsigned char *)b;
    for (;;) {
        unsigned int ca = letra_minuscula(&pa);
        unsigned int cb = letra_minuscula(&pb);
        if (ca != cb)
            return 0;
        if (ca == 0)
            return 1;
    }
}

static int nome_valido(const char *nome)
{
    return nome != NULL && nome[0] != '\0' && strlen(nome) < TAM_NOME_GENERO;
}

static int indice_por_codigo(const TabelaGeneros *t, int codigo)
{
    if (t == NULL || codigo < 1)
        return -1;

    /* Intervalo semiaberto [inicio, fim): cada passo descarta metade. */
    int inicio = 0, fim = t->qtd;
    while (inicio < fim) {
        int meio = inicio + (fim - inicio) / 2;
        int atual = t->itens[meio].codigo;
        if (atual == codigo)
            return meio;
        if (atual < codigo)
            inicio = meio + 1;
        else
            fim = meio;
    }
    return -1;
}

void genero_criar(TabelaGeneros *t)
{
    if (t != NULL) {
        t->qtd = 0;
        t->proximo_codigo = 1;
    }
}

ResultadoGenero genero_inserir(TabelaGeneros *t, const char *nome, int *codigo_gerado)
{
    if (t == NULL || !nome_valido(nome))
        return GENERO_ERRO_PARAMETRO;
    if (genero_buscar_por_nome(t, nome) != NULL)
        return GENERO_ERRO_DUPLICADO;
    if (t->qtd >= MAX_GENEROS || t->proximo_codigo == INT_MAX)
        return GENERO_ERRO_CHEIA;

    Genero *novo = &t->itens[t->qtd++];
    novo->codigo = t->proximo_codigo++;
    memmove(novo->nome, nome, strlen(nome) + 1);
    if (codigo_gerado != NULL)
        *codigo_gerado = novo->codigo;
    return GENERO_OK;
}

const Genero *genero_buscar_por_codigo(const TabelaGeneros *t, int codigo)
{
    int indice = indice_por_codigo(t, codigo);
    return indice < 0 ? NULL : &t->itens[indice];
}

const Genero *genero_buscar_por_nome(const TabelaGeneros *t, const char *nome)
{
    if (t == NULL || !nome_valido(nome))
        return NULL;
    for (int i = 0; i < t->qtd; ++i)
        if (nomes_iguais(t->itens[i].nome, nome))
            return &t->itens[i];
    return NULL;
}

ResultadoGenero genero_atualizar_nome(TabelaGeneros *t, int codigo, const char *novo_nome)
{
    if (t == NULL || codigo < 1 || !nome_valido(novo_nome))
        return GENERO_ERRO_PARAMETRO;
    int indice = indice_por_codigo(t, codigo);
    if (indice < 0)
        return GENERO_ERRO_NAO_ENCONTRADO;
    const Genero *existente = genero_buscar_por_nome(t, novo_nome);
    if (existente != NULL && existente->codigo != codigo)
        return GENERO_ERRO_DUPLICADO;

    memmove(t->itens[indice].nome, novo_nome, strlen(novo_nome) + 1);
    return GENERO_OK;
}

ResultadoGenero genero_remover(TabelaGeneros *t, int codigo)
{
    if (t == NULL || codigo < 1)
        return GENERO_ERRO_PARAMETRO;
    int indice = indice_por_codigo(t, codigo);
    if (indice < 0)
        return GENERO_ERRO_NAO_ENCONTRADO;

    /* Os seguintes ocupam a lacuna; a ordem por codigo se mantem. */
    for (int i = indice; i + 1 < t->qtd; ++i)
        t->itens[i] = t->itens[i + 1];
    --t->qtd;
    return GENERO_OK;
}

void genero_listar(const TabelaGeneros *t)
{
    if (genero_vazia(t)) {
        puts("Nenhum genero cadastrado.");
        return;
    }
    for (int i = 0; i < t->qtd; ++i)
        printf("%d - %s\n", t->itens[i].codigo, t->itens[i].nome);
}

int genero_quantidade(const TabelaGeneros *t)
{
    return t == NULL ? 0 : t->qtd;
}

int genero_vazia(const TabelaGeneros *t)
{
    return genero_quantidade(t) == 0;
}
