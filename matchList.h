#ifndef MATCH_LIST_H
#define MATCH_LIST_H

#include "match.h"

/* 
 * Tipo abstrato de dados para a Lista Encadeada de Partidas.
 * A estrutura interna é ocultada no arquivo .c (ponteiro opaco).
 */
typedef struct match_list MatchList;
typedef struct match_node MatchNode;

/**
 * Cria e inicializa uma lista de partidas vazia.
 * @return Ponteiro para a nova MatchList alocada ou NULL em caso de falha.
 */
MatchList* match_list_create(void);

/**
 * Libera toda a memória alocada para a lista e para as partidas nela contidas.
 * @param list Ponteiro para a MatchList.
 */
void match_list_free(MatchList *list);

/**
 * Insere uma partida no final da lista encadeada.
 * @param list Ponteiro para a MatchList.
 * @param m Ponteiro para a partida (Match) criada.
 * @return 1 se inserido com sucesso, 0 se falhar.
 */
int match_list_insert_end(MatchList *list, Match *m);

/**
 * Retorna a quantidade de partidas atualmente na lista.
 * @param list Ponteiro para a MatchList.
 * @return Quantidade de partidas.
 */
int match_list_size(const MatchList *list);

/**
 * Retorna o primeiro nó da lista para percorrer as partidas na apuração.
 * @param list Ponteiro para a MatchList.
 * @return Ponteiro para o primeiro MatchNode ou NULL se a lista estiver vazia.
 */
MatchNode* match_list_get_first(const MatchList *list);

/**
 * Retorna o próximo nó da lista encadeada.
 * @param node Ponteiro para o nó atual.
 * @return Ponteiro para o próximo MatchNode ou NULL se for o fim da lista.
 */
MatchNode* match_list_get_next(const MatchNode *node);

/**
 * Retorna o ponteiro para a partida (Match) contida no nó informado.
 * @param node Ponteiro para o MatchNode.
 * @return Ponteiro para a Match associada.
 */
Match* match_node_get_match(const MatchNode *node);

#endif /* MATCH_LIST_H */
