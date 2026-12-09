#include "genero.h"
#include "obra.h"
#ifdef COM_MYSQL
#include "banco.h"
#endif
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif

/* Comandos de entrada usam fgets para ler nomes com espacos. */
static int ler_linha(const char *rotulo, char *dest, int tam) {
    for (;;) {
        fputs(rotulo,stdout);
        fflush(stdout);
        if (!fgets(dest,tam,stdin)) return 0;
        size_t n = strcspn(dest,"\r\n");
        if (dest[n] == '\0' && !feof(stdin)) {
            int c = getchar();
            if (c != '\n' && c != EOF && c != '\r') {
                do { c = getchar(); } while (c != '\n' && c != EOF);
                puts("Entrada longa demais. Tente novamente.");
                continue;
            }
            if (c == '\r') {
                int prox = getchar();
                if (prox != '\n' && prox != EOF) ungetc(prox,stdin);
            }
        }
        while (n && isspace((unsigned char)dest[n-1])) n--;
        dest[n] = '\0';
        size_t inicio=0;
        while (dest[inicio] && isspace((unsigned char)dest[inicio])) inicio++;
        if (inicio) memmove(dest,dest+inicio,n-inicio+1);
        if (*dest) return 1;
        puts("Campo vazio. Tente novamente.");
    }
}

static int ler_int(const char *rotulo, int min, int max, int *valor) {
    char linha[48], *fim;
    while (ler_linha(rotulo,linha,sizeof linha)) {
        errno=0;
        long v=strtol(linha,&fim,10);
        if (errno==0 && fim!=linha && !*fim && v>=min && v<=max) {
            *valor=(int)v;
            return 1;
        }
        puts("Numero invalido. Tente novamente.");
    }
    return 0;
}

static int ler_obra(Obra *o, const TabelaGeneros *g, int atualiza) {
    const Genero *gen=NULL;
    int tipo;
    if (!ler_linha(atualiza ? "Titulo exato a atualizar: " : "Titulo: ",
                   o->titulo,TAM_TITULO)) return 0;
    if (!ler_int("Tipo (1 filme, 2 seriado): ",1,2,&tipo)) return 0;
    o->tipo=tipo==1 ? TIPO_FILME : TIPO_SERIADO;
    genero_listar(g);
    do {
        if (!ler_int("Codigo do genero: ",1,INT_MAX,&o->codigo_genero)) return 0;
        gen=genero_buscar_por_codigo(g,o->codigo_genero);
        if (!gen) puts("Genero nao encontrado.");
    } while (!gen);
    return ler_int("Duracao em minutos: ",1,INT_MAX,&o->duracao);
}

static void mostrar_obra(const Obra *o, const TabelaGeneros *g) {
    if (!o) { puts("Obra nao encontrada."); return; }
    const Genero *gen=genero_buscar_por_codigo(g,o->codigo_genero);
    printf("%s | %s | %s | %d min\n",o->titulo,
           o->tipo==TIPO_FILME ? "Filme" : "Seriado",
           gen ? gen->nome : "Genero indisponivel",o->duracao);
}

static void listar(const ListaObras *l, const TabelaGeneros *g) {
    if (obra_vazia(l)) { puts("Catalogo vazio."); return; }
    for (const NoObra *n=l->inicio;n;n=n->prox) mostrar_obra(&n->dado,g);
    printf("Total: %d\n",obra_quantidade(l));
}

static void menu(int memoria) {
    printf("\n=== MiauNet | %s ===\n",memoria ? "demonstracao em memoria" : "MySQL");
    puts("1 Cadastrar obra\n2 Buscar obra por titulo\n3 Listar obras\n"
         "4 Atualizar obra\n5 Remover obra\n6 Listar generos");
    if (!memoria) puts("7 Catalogo por genero e tipo (JOIN)\n8 Contagem por genero (LEFT JOIN)\n"
                       "9 Acima da media do mesmo genero e tipo");
    else puts("10 Cadastrar genero\n11 Buscar genero por codigo\n12 Renomear genero\n13 Remover genero");
    puts("0 Sair");
}

static void estado_obra(ResultadoObra r) {
    switch(r) {
        case OBRA_OK: puts("Operacao concluida."); break;
        case OBRA_ERRO_PARAMETRO: puts("Dados invalidos."); break;
        case OBRA_ERRO_MEMORIA: puts("Falha de alocacao."); break;
        case OBRA_ERRO_DUPLICADA: puts("Titulo ja cadastrado."); break;
        case OBRA_ERRO_NAO_ENCONTRADA: puts("Obra nao encontrada."); break;
        case OBRA_ERRO_VAZIA: puts("Catalogo vazio."); break;
    }
}

static void estado_genero(ResultadoGenero r) {
    switch(r) {
        case GENERO_OK: puts("Operacao concluida."); break;
        case GENERO_ERRO_PARAMETRO: puts("Dados invalidos."); break;
        case GENERO_ERRO_CHEIA: puts("Vetor de generos cheio."); break;
        case GENERO_ERRO_DUPLICADO: puts("Nome ja cadastrado."); break;
        case GENERO_ERRO_NAO_ENCONTRADO: puts("Genero nao encontrado."); break;
    }
}

static int modo_memoria(void) {
    ListaObras l; TabelaGeneros g;
    obra_criar(&l); genero_criar(&g);
    (void)genero_inserir(&g,"Ação",NULL);
    (void)genero_inserir(&g,"Animação",NULL);
    (void)genero_inserir(&g,"Comédia",NULL);
    int op;
    char chave[TAM_TITULO],nome[TAM_NOME_GENERO];
    for (;;) {
        int codigo;
        Obra o;
        menu(1);
        if (!ler_int("> ",0,13,&op) || op==0) break;
        switch(op) {
            case 1: case 4:
                if (!genero_quantidade(&g)) { puts("Cadastre um genero antes."); break; }
                if (!ler_obra(&o,&g,op==4)) goto fechar;
                if (op==1) estado_obra(obra_inserir(&l,o.titulo,o.tipo,o.codigo_genero,o.duracao));
                else estado_obra(obra_atualizar(&l,o.titulo,o.tipo,o.codigo_genero,o.duracao));
                break;
            case 2:
                if (!ler_linha("Titulo exato: ",chave,sizeof chave)) goto fechar;
                mostrar_obra(obra_buscar_por_titulo(&l,chave),&g);
                break;
            case 3: listar(&l,&g); break;
            case 5:
                if (!ler_linha("Titulo exato a remover: ",chave,sizeof chave)) goto fechar;
                if (obra_buscar_por_titulo(&l,chave)) {
                    if (!ler_int("Confirmar remocao? (1 sim, 0 nao): ",0,1,&codigo)) goto fechar;
                    if (!codigo) { puts("Remocao cancelada."); break; }
                }
                estado_obra(obra_remover(&l,chave)); break;
            case 6: genero_listar(&g); break;
            case 10:
                if (!ler_linha("Nome: ",nome,sizeof nome)) goto fechar;
                estado_genero(genero_inserir(&g,nome,NULL)); break;
            case 11: case 12: case 13:
                if (!ler_int("Codigo do genero: ",1,INT_MAX,&codigo)) goto fechar;
                if (op==11) {
                    const Genero *gen=genero_buscar_por_codigo(&g,codigo);
                    if (gen) printf("%d | %s\n",gen->codigo,gen->nome);
                    else puts("Genero nao encontrado.");
                } else if (op==12) {
                    if (!ler_linha("Novo nome: ",nome,sizeof nome)) goto fechar;
                    estado_genero(genero_atualizar_nome(&g,codigo,nome));
                } else if (obra_contar_por_genero(&l,codigo)) {
                    puts("Genero em uso: remova ou reclassifique as obras primeiro.");
                } else estado_genero(genero_remover(&g,codigo));
                break;
            default: puts("Escolha uma opcao do menu."); break;
        }
    }
fechar:
    obra_destruir(&l);
    return EXIT_SUCCESS;
}

#ifdef COM_MYSQL
static int modo_mysql(void) {
    MYSQL *db=banco_abrir();
    if (!db) return EXIT_FAILURE;
    printf("Conectado ao MySQL: %s\n",mysql_get_server_info(db));
    for (;;) {
        int op, r;
        menu(0);
        if (!ler_int("> ",0,9,&op) || op==0) break;
        if (op>=7) { (void)banco_consulta(db,op-6); continue; }
        if (op==5) {
            char chave[TAM_TITULO]; int confirma;
            if (!ler_linha("Titulo exato a remover: ",chave,sizeof chave) ||
                !ler_int("Confirmar remocao? (1 sim, 0 nao): ",0,1,&confirma)) break;
            if (!confirma) { puts("Remocao cancelada."); continue; }
            r=banco_remover(db,chave);
            if (r>=0) puts(r ? "Obra removida no MySQL." : "Obra nao encontrada.");
            continue;
        }
        TabelaGeneros g;
        if (!banco_carregar_generos(db,&g)) continue;
        if (op==6) { genero_listar(&g); continue; }
        if (op==1 || op==4) {
            Obra o;
            if (!genero_quantidade(&g)) { puts("Execute o SQL de generos primeiro."); continue; }
            if (!ler_obra(&o,&g,op==4)) break;
            r=op==1 ? banco_inserir(db,&o) : banco_atualizar(db,&o);
            if (r==1) puts(op==1 ? "Obra cadastrada no MySQL." : "Obra atualizada no MySQL.");
            else if (!r) puts("Obra nao encontrada.");
            continue;
        }
        char chave[TAM_TITULO];
        if (op==2 && !ler_linha("Titulo exato: ",chave,sizeof chave)) break;
        ListaObras l;
        obra_criar(&l);
        if (banco_carregar_obras(db,&l)) {
            if (op==2) mostrar_obra(obra_buscar_por_titulo(&l,chave),&g);
            else listar(&l,&g);
        }
        obra_destruir(&l);
    }
    mysql_close(db);
    return EXIT_SUCCESS;
}
#endif

int main(int argc,char **argv) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    if (argc==2 && !strcmp(argv[1],"--memoria")) return modo_memoria();
#ifdef COM_MYSQL
    if (argc==1 || (argc==2 && !strcmp(argv[1],"--mysql"))) return modo_mysql();
#else
    if (argc==1) return modo_memoria();
    if (argc==2 && !strcmp(argv[1],"--mysql")) {
        fputs("Versao sem MySQL. Recompile com COM_MYSQL.\n",stderr);
        return EXIT_FAILURE;
    }
#endif
    fprintf(stderr,"Uso: %s [--mysql | --memoria]\n",argv[0]);
    return EXIT_FAILURE;
}
