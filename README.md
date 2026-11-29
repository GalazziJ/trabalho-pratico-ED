# Fechando o Campeonato - Estrutura de Dados

Este projeto implementa em C a apuração de um campeonato de futebol de pontos corridos, com 10 times e 45 partidas. O programa carrega os arquivos `times.csv` e `partidas.csv` em memória usando **listas encadeadas**, atualiza as estatísticas de cada time, monta a tabela de classificação, imprime o resumo do campeonato e grava a tabela no arquivo `classificacao.csv`. A execução vai do início ao fim, sem menu e sem interação com o usuário.

## Integrantes

- Jamille Galazi da Fé - 20252bsi0143
- Carlos Eduardo de Carvalho Barbosa - 20252bsi0178

## Como Executar

### 1. Clone o repositório
```bash
git clone https://github.com/GalazziJ/trabalho-pratico-ED.git
cd trabalho-pratico-ED
```

### 2. Compile
```bash
make
```
Isso gera o executável `campeonato`. O projeto foi desenvolvido e testado no Ubuntu 22.04 (WSL 2) com GCC 11.

### 3. Execute
```bash
./campeonato
```
O programa lê o `times.csv` e o `partidas.csv` da pasta atual, imprime a tabela de classificação e o resumo na tela e grava a tabela em `classificacao.csv`.

### 4. Limpe os arquivos gerados (opcional)
```bash
make clean
```

### Cenários de teste
O arquivo `times.csv` é sempre o mesmo. Para testar um cenário, copie o arquivo correspondente da pasta `testes/` para `partidas.csv`:

- **Campeonato não iniciado** (`partidas_vazio.csv`): apenas o cabeçalho. A tabela sai zerada, com os times na ordem dos IDs, e o resumo informa que nenhuma partida foi disputada.
- **Campeonato em andamento** (`partidas_parcial.csv`): 20 das 45 partidas. O resumo indica o líder, ainda não o campeão.
- **Campeonato encerrado** (`partidas_completo.csv`): as 45 partidas. O resumo indica o campeão.

```bash
cp testes/partidas_parcial.csv partidas.csv
./campeonato
```

O `partidas.csv` da raiz do repositório é o do cenário completo. Depois de testar outro cenário, restaure-o com `cp testes/partidas_completo.csv partidas.csv`.

## Estrutura do Repositório

```
.
├── Makefile                 # compila o projeto e gera o executável campeonato
├── README.md                # documentação do projeto
├── .gitignore               # evita versionar o executável e os arquivos gerados
├── main.c                   # programa principal: carga, apuração, classificação e relatório
│
├── team.h / team.c              # TAD Team: um time e suas estatísticas
├── teamList.h / teamList.c      # TAD TeamList: coleção de times (lista duplamente encadeada)
├── match.h / match.c            # TAD Match: uma partida
├── matchList.h / matchList.c    # TAD MatchList: coleção de partidas (lista encadeada)
│
├── times.csv                # entrada: os 10 times
├── partidas.csv             # entrada: as partidas (cenário completo)
└── testes/                  # cenários de teste
    ├── partidas_vazio.csv       # campeonato não iniciado
    ├── partidas_parcial.csv     # campeonato em andamento (20 de 45 partidas)
    └── partidas_completo.csv    # campeonato encerrado (45 partidas)
```

O executável `campeonato`, os arquivos objeto (`.o`) e o `classificacao.csv` são gerados ao compilar e executar o programa, por isso não ficam no repositório.

## Principais TADs

Em todos os TADs, a struct é definida no arquivo `.c` e só é acessada pelas funções declaradas no `.h`.

### 1. Team (team.h/c)
**Objetivo**: Representar um time e suas estatísticas acumuladas.

**Estrutura**:
```c
struct team {
    int id;
    char name[50];
    int wins;
    int draws;
    int losses;
    int goals_scored;
    int goals_conceded;
};
```

**Operações principais**:
- `team_create(id, name)` – cria um time com as estatísticas zeradas (devolve NULL em falha de memória)
- `team_register_result(t, goals_scored, goals_conceded)` – soma os gols e conta uma vitória, um empate ou uma derrota
- `team_goal_difference(t)` – devolve o saldo de gols (GM - GS)
- `team_points(t)` – devolve os pontos ganhos (3 por vitória + 1 por empate)
- `team_free(t)` – libera o time

### 2. Match (match.h/c)
**Objetivo**: Representar uma partida, com os mesmos campos de uma linha do `partidas.csv`.

**Estrutura**:
```c
struct match {
    int id;
    int team1_id;
    int team2_id;
    int goals1;
    int goals2;
};
```

**Operações principais**:
- `match_create(id, team1_id, team2_id, goals1, goals2)` – cria uma partida (devolve NULL em falha de memória)
- `match_goal_difference(m)` – devolve a diferença de gols em valor absoluto, usada para achar a maior goleada
- `match_free(m)` – libera a partida

A partida apenas guarda os dados lidos. Quem atualiza as estatísticas dos times é a apuração.

### 3. TeamList (teamList.h/c)
**Objetivo**: Guardar a coleção de times em uma **lista duplamente encadeada**. É usada tanto para os times lidos do arquivo quanto para a lista ordenada da classificação.

**Estruturas**:
```c
struct team_node {
    Team *team;
    struct team_node *prev;
    struct team_node *next;
};

struct team_list {
    TeamNode *head;
    TeamNode *tail;
    int size;
};
```

**Operações principais**:
- `team_list_create()` – cria uma lista vazia (devolve NULL em falha de memória)
- `team_list_insert_end(list, t)` – insere um time no final da lista
- `team_list_insert_sorted(list, t)` – insere um time mantendo a lista na ordem da classificação, seguindo os cinco critérios de desempate
- `team_list_find_by_id(list, id)` – busca um time pelo ID
- `team_list_size(list)` – devolve a quantidade de times
- `team_list_get_first(list)`, `team_list_get_next(node)`, `team_list_get_prev(node)` e `team_node_get_team(node)` – percorrem a lista nos dois sentidos e acessam o time de cada nó
- `team_list_free(list, free_teams)` – libera os nós e a lista; só libera também os times se `free_teams` for diferente de 0

### 4. MatchList (matchList.h/c)
**Objetivo**: Guardar a coleção de partidas em uma **lista encadeada**, na mesma ordem em que aparecem no `partidas.csv`.

**Estruturas**:
```c
struct match_node {
    Match *match;
    struct match_node *next;
};

struct match_list {
    MatchNode *head;
    MatchNode *tail;
    int size;
};
```

**Operações principais**:
- `match_list_create()` – cria uma lista vazia (devolve NULL em falha de memória)
- `match_list_insert_end(list, m)` – insere uma partida no final da lista, em tempo constante, graças ao ponteiro `tail`
- `match_list_size(list)` – devolve a quantidade de partidas
- `match_list_get_first(list)`, `match_list_get_next(node)` e `match_node_get_match(node)` – percorrem a lista e acessam a partida de cada nó
- `match_list_free(list)` – libera os nós, as partidas e a lista

## Principais Decisões de Implementação

### Saldo e pontos calculados, nunca armazenados
O `Team` guarda apenas V, E, D, GM e GS. O saldo de gols e os pontos ganhos são calculados a partir desses cinco campos sempre que são pedidos, o que evita que fiquem inconsistentes com as estatísticas.

### Estruturas encapsuladas
Como as structs ficam no `.c`, o restante do programa só acessa times e partidas pelas funções do `.h`. Isso mantém cada módulo com uma responsabilidade clara.

### Classificação por inserção ordenada
Em vez de usar um algoritmo de ordenação separado, o programa percorre os times já apurados e insere cada um em uma nova lista, com `team_list_insert_sorted`, que a mantém ordenada. A comparação entre dois times fica em uma função auxiliar interna do `teamList.c`. Os critérios seguem a ordem abaixo, e cada um só é usado quando há empate em todos os anteriores:

1. maior número de pontos ganhos (PG);
2. maior número de vitórias (V);
3. maior saldo de gols (S);
4. maior número de gols marcados (GM);
5. menor ID.

### Mesmos ponteiros nas duas listas
A lista da classificação guarda os mesmos ponteiros da lista original, e não cópias dos times. Por isso, o `team_list_free` recebe a flag `free_teams`: na lista original ela vale 1 e libera os times, e na lista da classificação vale 0 e libera apenas os nós. Assim, cada time é liberado uma única vez, evitando a liberação dupla.

### Desempates do resumo
- **Melhor ataque** e **melhor defesa**: em caso de empate, vale o time mais bem classificado.
- **Maior goleada**: em caso de empate, vale a primeira partida do arquivo. Para isso, ao percorrer as partidas, a goleada só é substituída quando a diferença encontrada é estritamente maior que a atual.

### Campeão ou líder
O resumo só indica "Campeão" quando as 45 partidas foram disputadas. Antes disso, indica "Líder".

### Alinhamento de nomes com acento
O formato `%-15s` do `printf` conta bytes, e não caracteres. Como o "õ" de *ESCorpiões* ocupa 2 bytes, a coluna ficaria desalinhada. Por isso, o `main.c` imprime o nome e completa com espaços contando apenas os caracteres visíveis (os bytes de continuação do UTF-8 não entram na conta), o que mantém a tabela alinhada.

### Leitura dos arquivos
A primeira linha de cada CSV é o cabeçalho e é ignorada. A leitura é feita linha a linha, e o nome do time é lido até o fim da linha sem incluir os caracteres `\r` e `\n`, de modo que arquivos salvos no formato do Windows funcionam da mesma forma. Linhas vazias ou incompletas são puladas. Se o `times.csv` ou o `partidas.csv` não puder ser aberto, o programa mostra uma mensagem de erro e termina.

### Partidas com times inexistentes
Na apuração, uma partida que cita um ID de time que não existe, ou que coloca um time contra ele mesmo, é ignorada com um aviso, para não causar erro de ponteiro nulo nem contar o mesmo time duas vezes.

### Total de partidas
O total do campeonato não é fixo no código. Ele é calculado a partir do número de times lidos, como `n * (n - 1) / 2`, já que em um turno de pontos corridos cada time enfrenta todos os outros uma vez. Com 10 times, são 45 partidas.

### Gerenciamento de memória
Toda a memória alocada com `malloc` é liberada antes do fim do programa. O nome do time é copiado com `strncpy`, e o terminador da string é colocado manualmente, para que um nome muito grande não estoure o vetor.

## Exemplo de Saída

Saída esperada para o cenário completo:

```
Pos ID   Time               V    E   D    GM   GS   S    PG
1   6    NETunos            5    2   2    21   9    12   17
2   7    LOOPardos          5    1   3    14   12   2    16
3   4    PYthons            4    3   2    13   9    4    15
4   1    ESCorpiões         4    3   2    14   19   -5   15
5   2    SemCTRL            3    3   3    15   13   2    12
6   5    SeQueLas           3    1   5    13   18   -5   10
7   9    REACTivos          2    4   3    14   12   2    10
8   8    RUSTicos           2    4   3    12   10   2    10
9   0    JAVAlis            2    4   3    15   21   -6   10
10  3    GOrilas            1    3   5    8    16   -8   6

===== Resumo do campeonato =====
Partidas disputadas: 45 de 45
Campeão: NETunos (17 pontos)
Melhor ataque: NETunos (21 gols marcados)
Melhor defesa: NETunos (9 gols sofridos)
Maior goleada: ESCorpiões 0 x 5 RUSTicos
```

A mesma tabela é gravada em `classificacao.csv`:

```
Pos,ID,Time,V,E,D,GM,GS,S,PG
1,6,NETunos,5,2,2,21,9,12,17
2,7,LOOPardos,5,1,3,14,12,2,16
...
```