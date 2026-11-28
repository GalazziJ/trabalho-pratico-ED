#include "matchList.h"
#include <stdlib.h>

// estrutura interna do nó da lista simplesmente encadeada
struct match_node {
    Match *match;
    struct match_node *next;
};

// estrutura interna da lista de partidas
// guarda head e tail para garantir inserção no final em O(1)
struct match_list {
    MatchNode *head;
    MatchNode *tail;
    int size;
};

MatchList* match_list_create(void) {
    MatchList *list = (MatchList *)malloc(sizeof(MatchList));
    if (list == NULL) {
        return NULL;
    }
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void match_list_free(MatchList *list) {
    if (list == NULL) {
        return;
    }

    MatchNode *curr = list->head;
    while (curr != NULL) {
        MatchNode *next = curr->next;
        match_free(curr->match); // libera a partida associada ao nó
        free(curr);              // libera o nó
        curr = next;
    }

    free(list); // libera o descritor da lista
}

// insere no final para preservar a ordem do arquivo partidas.csv,
// garantindo o critério de desempate da maior goleada (primeira partida lida)
int match_list_insert_end(MatchList *list, Match *m) {
    if (list == NULL || m == NULL) {
        return 0;
    }

    MatchNode *node = (MatchNode *)malloc(sizeof(MatchNode));
    if (node == NULL) {
        return 0;
    }

    node->match = m;
    node->next = NULL;

    if (list->tail == NULL) {
        // lista estava vazia
        list->head = node;
        list->tail = node;
    } else {
        list->tail->next = node;
        list->tail = node;
    }

    list->size++;
    return 1;
}

int match_list_size(const MatchList *list) {
    if (list == NULL) {
        return 0;
    }
    return list->size;
}

MatchNode* match_list_get_first(const MatchList *list) {
    if (list == NULL) {
        return NULL;
    }
    return list->head;
}

MatchNode* match_list_get_next(const MatchNode *node) {
    if (node == NULL) {
        return NULL;
    }
    return node->next;
}

Match* match_node_get_match(const MatchNode *node) {
    if (node == NULL) {
        return NULL;
    }
    return node->match;
}