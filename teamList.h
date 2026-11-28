#ifndef TEAM_LIST_H
#define TEAM_LIST_H

#include "team.h"

/*
 * Tipo abstrato de dados para a Lista Duplamente Encadeada de Times.
 * A estrutura interna é ocultada no arquivo .c (ponteiro opaco).
 */
typedef struct team_list TeamList;
typedef struct team_node TeamNode;

/**
 * Cria e inicializa uma lista duplamente encadeada de times vazia.
 * @return Ponteiro para a nova TeamList alocada ou NULL em caso de falha.
 */
TeamList* team_list_create(void);

/**
 * Libera toda a memória alocada para os nós e o descritor da lista.
 * Se free_teams for diferente de 0, também libera cada Team armazenado.
 * Passe 0 na lista de classificação (que compartilha os mesmos ponteiros
 * da lista original) para evitar liberação dupla.
 * @param list Ponteiro para a TeamList.
 * @param free_teams Flag indicando se os times devem ser liberados (1) ou não (0).
 */
void team_list_free(TeamList *list, int free_teams);

/**
 * Insere um time no final da lista duplamente encadeada.
 * @param list Ponteiro para a TeamList.
 * @param t Ponteiro para o time (Team) criado.
 * @return 1 se inserido com sucesso, 0 se falhar.
 */
int team_list_insert_end(TeamList *list, Team *t);

/**
 * Insere um time na lista mantendo a ordem de classificação:
 * 1. Maior número de pontos ganhos (PG)
 * 2. Maior número de vitórias (V)
 * 3. Maior saldo de gols (S)
 * 4. Maior número de gols marcados (GM)
 * 5. Menor ID
 * @param list Ponteiro para a TeamList ordenada.
 * @param t Ponteiro para o time (Team) a ser inserido.
 * @return 1 se inserido com sucesso, 0 se falhar.
 */
int team_list_insert_sorted(TeamList *list, Team *t);

/**
 * Busca um time na lista pelo seu identificador único (ID).
 * @param list Ponteiro para a TeamList.
 * @param id Identificador do time buscado.
 * @return Ponteiro para o Team encontrado ou NULL se não existir.
 */
Team* team_list_find_by_id(const TeamList *list, int id);

/**
 * Retorna a quantidade de times atualmente na lista.
 * @param list Ponteiro para a TeamList.
 * @return Quantidade de times.
 */
int team_list_size(const TeamList *list);

/**
 * Retorna o primeiro nó da lista para percorrê-la.
 * @param list Ponteiro para a TeamList.
 * @return Ponteiro para o primeiro TeamNode ou NULL se a lista estiver vazia.
 */
TeamNode* team_list_get_first(const TeamList *list);

/**
 * Retorna o próximo nó da lista duplamente encadeada.
 * @param node Ponteiro para o nó atual.
 * @return Ponteiro para o próximo TeamNode ou NULL se for o fim da lista.
 */
TeamNode* team_list_get_next(const TeamNode *node);

/**
 * Retorna o nó anterior da lista duplamente encadeada.
 * @param node Ponteiro para o nó atual.
 * @return Ponteiro para o TeamNode anterior ou NULL se for o início da lista.
 */
TeamNode* team_list_get_prev(const TeamNode *node);

/**
 * Retorna o ponteiro para o time (Team) contido no nó informado.
 * @param node Ponteiro para o TeamNode.
 * @return Ponteiro para o Team associado.
 */
Team* team_node_get_team(const TeamNode *node);

#endif /* TEAM_LIST_H */