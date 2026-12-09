# Programação e Estruturas de Dados: MiauNet, Parte 2

- **src/genero.h e src/genero.c**: TAD Genero, vetor estático ordenado por código.
- **src/obra.h e src/obra.c**: TAD Obra, lista encadeada simples dinâmica.
- **src/main.c**: menu com cadastro, busca, listagem, alteração e remoção de obras. Também permite gerenciar gêneros no modo memória.
- **tests/test_tads.c**: testes dos dois TADs.
- **ROTEIRO_VIDEO.md**: roteiro de até 10 minutos para gravar.

Os dois arquivos .h preservam as interfaces da Parte 1. Para demonstrar o CRUD persistente e as consultas SQL, use a pasta Banco_de_Dados do mesmo ZIP.

## Compilar a versão em memória, sem MySQL
Com GCC no Windows, execute nesta pasta:

    gcc -std=c11 -Wall -Wextra -pedantic src/main.c src/obra.c src/genero.c -o miaunet.exe
    .\miaunet.exe --memoria

No Linux, troque o destino por -o miaunet e execute ./miaunet --memoria.

Com CMake, os testes podem ser executados assim:

    cmake -S . -B build
    cmake --build build --config Release
    ctest --test-dir build -C Release --output-on-failure

A versão em memória começa com três gêneros de exemplo e um catálogo vazio. Ao sair, ela libera a lista e não salva as obras. Isso é esperado; a persistência fica no modo MySQL.

Verificado em Linux: compilação C11 com avisos estritos, testes dos dois TADs
e menu em memória com cadastro, busca, alteração, remoção e bloqueio da
exclusão de gênero em uso.
