#include "genero.h"
#include "obra.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static void testar_generos(void)
{
    TabelaGeneros t;
    int acao, drama, terror;
    char nome_longo[TAM_NOME_GENERO + 1];
    memset(nome_longo, 'x', sizeof nome_longo - 1);
    nome_longo[sizeof nome_longo - 1] = '\0';

    genero_criar(NULL);
    assert(genero_vazia(NULL));
    assert(genero_quantidade(NULL) == 0);
    genero_criar(&t);
    assert(genero_vazia(&t));
    assert(genero_buscar_por_codigo(&t, 1) == NULL);
    assert(genero_buscar_por_nome(&t, NULL) == NULL);
    assert(genero_inserir(NULL, "Drama", NULL) == GENERO_ERRO_PARAMETRO);
    assert(genero_inserir(&t, "", NULL) == GENERO_ERRO_PARAMETRO);
    assert(genero_inserir(&t, nome_longo, NULL) == GENERO_ERRO_PARAMETRO);
    assert(genero_remover(&t, 0) == GENERO_ERRO_PARAMETRO);
    assert(genero_remover(&t, 1) == GENERO_ERRO_NAO_ENCONTRADO);
    assert(genero_atualizar_nome(&t, 1, "Comedia") == GENERO_ERRO_NAO_ENCONTRADO);
    genero_listar(&t);

    assert(genero_inserir(&t, "Ação", &acao) == GENERO_OK && acao == 1);
    assert(genero_inserir(&t, "Drama", &drama) == GENERO_OK && drama == 2);
    assert(genero_inserir(&t, "AÇãO", NULL) == GENERO_ERRO_DUPLICADO);
    assert(genero_buscar_por_nome(&t, "AÇÃO")->codigo == acao);
    assert(genero_buscar_por_nome(&t, "DraMA")->codigo == drama);
    assert(genero_buscar_por_nome(&t, "Acao") == NULL);
    assert(genero_atualizar_nome(&t, drama, "Ação") == GENERO_ERRO_DUPLICADO);
    assert(genero_atualizar_nome(&t, drama, "Suspense") == GENERO_OK);
    assert(strcmp(genero_buscar_por_codigo(&t, drama)->nome, "Suspense") == 0);
    assert(genero_remover(&t, acao) == GENERO_OK);
    assert(genero_buscar_por_codigo(&t, acao) == NULL);
    assert(t.itens[0].codigo == drama);
    assert(genero_inserir(&t, "Terror", &terror) == GENERO_OK && terror == 3);
    assert(genero_quantidade(&t) == 2);
    genero_listar(&t);

    while (genero_quantidade(&t) < MAX_GENEROS) {
        char nome[30];
        snprintf(nome, sizeof nome, "Genero %d", t.proximo_codigo);
        assert(genero_inserir(&t, nome, NULL) == GENERO_OK);
    }
    assert(genero_inserir(&t, "Overflow", NULL) == GENERO_ERRO_CHEIA);
    assert(genero_quantidade(&t) == MAX_GENEROS);
}

static void testar_obras(void)
{
    ListaObras l;
    char titulo_longo[TAM_TITULO + 1];
    memset(titulo_longo, 'x', sizeof titulo_longo - 1);
    titulo_longo[sizeof titulo_longo - 1] = '\0';

    obra_criar(NULL);
    assert(obra_vazia(NULL));
    assert(obra_quantidade(NULL) == 0);
    obra_criar(&l);
    assert(obra_vazia(&l) && l.inicio == NULL && l.fim == NULL);
    assert(obra_buscar_por_titulo(&l, "Duna") == NULL);
    assert(obra_remover(&l, "Duna") == OBRA_ERRO_VAZIA);
    assert(obra_atualizar(&l, "Duna", TIPO_FILME, 1, 100) == OBRA_ERRO_VAZIA);
    assert(obra_listar_todas(&l) == 0);
    assert(obra_inserir(&l, titulo_longo, TIPO_FILME, 1, 100) == OBRA_ERRO_PARAMETRO);
    assert(obra_inserir(&l, "", TIPO_FILME, 1, 100) == OBRA_ERRO_PARAMETRO);
    assert(obra_inserir(&l, "Duna", (TipoObra)2, 1, 100) == OBRA_ERRO_PARAMETRO);
    assert(obra_inserir(&l, "Duna", TIPO_FILME, 0, 100) == OBRA_ERRO_PARAMETRO);
    assert(obra_inserir(&l, "Duna", TIPO_FILME, 1, 0) == OBRA_ERRO_PARAMETRO);

    assert(obra_inserir(&l, "Duna", TIPO_FILME, 1, 155) == OBRA_OK);
    assert(l.inicio == l.fim);
    assert(obra_inserir(&l, "Duna", TIPO_SERIADO, 2, 42) == OBRA_ERRO_DUPLICADA);
    assert(obra_inserir(&l, "duna", TIPO_SERIADO, 2, 42) == OBRA_OK);
    assert(obra_inserir(&l, "Arcane", TIPO_SERIADO, 2, 40) == OBRA_OK);
    assert(obra_quantidade(&l) == 3);
    assert(l.inicio->prox->prox == l.fim && l.fim->prox == NULL);
    assert(obra_buscar_por_titulo(&l, "Duna")->duracao == 155);
    assert(obra_buscar_por_titulo(&l, "DUNA") == NULL);
    assert(obra_atualizar(&l, "Inexistente", TIPO_FILME, 1, 50) == OBRA_ERRO_NAO_ENCONTRADA);
    assert(obra_atualizar(&l, "duna", TIPO_FILME, 1, 153) == OBRA_OK);
    assert(obra_buscar_por_titulo(&l, "duna")->duracao == 153);
    assert(obra_contar_por_genero(&l, 1) == 2);
    assert(obra_listar_por_genero(&l, 1) == 2);
    assert(obra_listar_por_tipo(&l, TIPO_SERIADO) == 1);
    assert(obra_listar_todas(&l) == 3);

    assert(obra_remover(&l, "Inexistente") == OBRA_ERRO_NAO_ENCONTRADA);
    assert(obra_remover(&l, "duna") == OBRA_OK);
    assert(l.inicio->prox == l.fim);
    assert(obra_remover(&l, "Arcane") == OBRA_OK);
    assert(l.inicio == l.fim && l.fim->prox == NULL);
    assert(obra_remover(&l, "Duna") == OBRA_OK);
    assert(obra_vazia(&l) && l.inicio == NULL && l.fim == NULL);

    assert(obra_inserir(&l, "Duna", TIPO_FILME, 1, 155) == OBRA_OK);
    assert(obra_inserir(&l, "Arcane", TIPO_SERIADO, 2, 40) == OBRA_OK);
    assert(obra_remover(&l, "Duna") == OBRA_OK);
    assert(l.inicio == l.fim && strcmp(l.inicio->dado.titulo, "Arcane") == 0);
    assert(obra_inserir(&l, "Duna", TIPO_FILME, 1, 155) == OBRA_OK);
    obra_destruir(&l);
    assert(obra_vazia(&l) && l.inicio == NULL && l.fim == NULL);
    obra_destruir(&l);
    obra_destruir(NULL);
}

int main(void)
{
    testar_generos();
    testar_obras();
    puts("Testes dos dois TADs passaram.");
    return 0;
}
