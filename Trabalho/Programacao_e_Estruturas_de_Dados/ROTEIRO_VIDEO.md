# Um vídeo para PED e Banco de Dados
Tempo sugerido: 7 a 8 minutos. O limite de PED é 10 minutos.

## 0:00 a 1:00 | Modelo
“Escolhi Obra como entidade do CRUD. Cada obra é um filme ou seriado. A chave primária é o título. O código do gênero é a chave estrangeira: um gênero pode classificar várias obras, mas cada obra tem só um gênero.”

Mostre as duas tabelas. O MySQL é a base persistente. A struct Obra representa um registro no C; ListaObras guarda os nós em memória.

## 1:00 a 3:00 | Estruturas, frequência e custo
Abra obra.h e genero.h. Obra usa lista encadeada simples dinâmica: o catálogo cresce sem limite fixo e a remoção não desloca outras obras. Não é pilha nem fila: dá para buscar ou remover por título em qualquer posição. A busca sequencial e a listagem custam O(n). Ligar um nó ao fim é O(1), mas a checagem de duplicidade faz a inserção completa custar O(n).

Genero é pequeno e a busca por código é frequente. O vetor estático ordenado permite busca binária O(log n) por código. Com 15 gêneros, a busca compara no máximo quatro posições do meio. A remoção desloca elementos, O(n), mas é rara.

## 3:00 a 4:00 | Explique uma função primordial
Mostre obra_remover em obra.c. Os ponteiros atual e anterior percorrem os nós até encontrar o título. Se remover o primeiro, muda inicio; se for do meio, anterior aponta para o seguinte; se for o último, atualiza fim. Só o nó removido é liberado com free. Encontrar o nó custa O(n); religar depois que o achou custa O(1), sem deslocar obras. Mostre também o caso da lista vazia e a verificação de malloc na inserção.

## 4:00 a 7:30 | Rode o exemplo integrado
1. Abra miaunet --mysql com o MySQL já inicializado. Não grave senhas.
2. Cadastre dois filmes de Aventura (código 3), por exemplo Expedição Azul, 140 min, e Mapa Secreto, 100 min. Use títulos que ainda não estejam no seu banco.
3. Busque, liste e atualize Mapa Secreto para 110 min. Se forem os únicos dois filmes de Aventura, a média é de 125 min.
4. Execute as opções 7, 8 e 9. Mostre o gênero de cada obra, os totais por gênero e os filmes acima da média. Os resultados podem variar se já houver obras no banco.
5. Feche e reabra o app para mostrar que a obra persiste. Remova Mapa Secreto pelo C e busque novamente; o título não deve aparecer. Remova também a outra obra de teste se quiser deixar a base como estava.
6. Se sobrar tempo, abra --memoria e busque um gênero pelo código (opção 11) para mostrar a operação do vetor. Explique que esse modo não grava no banco.

Para fechar: “Em PED, eu justifico como o C representa e manipula os dados. Em Banco de Dados, mostro que a entidade persiste no MySQL e se relaciona com os gêneros nas consultas.”
