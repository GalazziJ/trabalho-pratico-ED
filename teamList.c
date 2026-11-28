#include "teamList.h"
#include <stdlib.h>

// nó da lista duplamente encadeada de times
struct team_node {
    Team *team;
    struct team_node *prev;
    struct team_node *next;
};

// descritor da lista duplamente encadeada
// guarda head e tail para inserção no final em O(1) e percurso nos dois sentidos
struct team_list {
    TeamNode *head;
    TeamNode *tail;
    int size;
};

// função auxiliar interna (static) que decide se o time 'a' deve ficar
// antes do time 'b' na tabela de classificação
// retorna 1 se 'a' vem antes de 'b', e 0 caso contrário
static int team_comes_before(Team *a, Team *b) {
    // 1º critério: maior número de pontos ganhos (PG)
    int pg_a = team_points(a);
    int pg_b = team_points(b);
    if (pg_a != pg_b) {
        return pg_a > pg_b;
    }

    // 2º critério: maior número de vitórias (V)
    int v_a = team_wins(a);
    int v_b = team_wins(b);
    if (v_a != v_b) {
        return v_a > v_b;
    }

    // 3º critério: maior saldo de gols (S)
    int s_a = team_goal_difference(a);
    int s_b = team_goal_difference(b);
    if (s_a != s_b) {
        return s_a > s_b;
    }

    // 4º critério: maior número de gols marcados (GM)
    int gm_a = team_goals_scored(a);
    int gm_b = team_goals_scored(b);
    if (gm_a != gm_b) {
        return gm_a > gm_b;
    }

    // 5º critério: menor ID
    return team_id(a) < team_id(b);
}

TeamList* team_list_create(void) {
    TeamList *list = (TeamList *)malloc(sizeof(TeamList));
    if (list == NULL) {
        return NULL;
    }
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void team_list_free(TeamList *list, int free_teams) {
    if (list == NULL) {
        return;
    }

    TeamNode *curr = list->head;
    while (curr != NULL) {
        TeamNode *next = curr->next;
        // só libera o Team se a flag estiver ativa (evita double free na lista ordenada)
        if (free_teams && curr->team != NULL) {
            team_free(curr->team);
        }
        free(curr);
        curr = next;
    }

    free(list);
}

int team_list_insert_end(TeamList *list, Team *t) {
    if (list == NULL || t == NULL) {
        return 0;
    }

    TeamNode *node = (TeamNode *)malloc(sizeof(TeamNode));
    if (node == NULL) {
        return 0;
    }

    node->team = t;
    node->prev = list->tail;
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

int team_list_insert_sorted(TeamList *list, Team *t) {
    if (list == NULL || t == NULL) {
        return 0;
    }

    TeamNode *node = (TeamNode *)malloc(sizeof(TeamNode));
    if (node == NULL) {
        return 0;
    }
    node->team = t;
    node->prev = NULL;
    node->next = NULL;

    // caso 1: lista vazia
    if (list->head == NULL) {
        list->head = node;
        list->tail = node;
        list->size++;
        return 1;
    }

    // avança enquanto o time atual da lista vier antes do novo time 't'
    TeamNode *curr = list->head;
    while (curr != NULL && !team_comes_before(t, curr->team)) {
        curr = curr->next;
    }

    if (curr == list->head) {
        // caso 2: insere no início (antes do head atual)
        node->next = list->head;
        list->head->prev = node;
        list->head = node;
    } else if (curr == NULL) {
        // caso 3: insere no final (depois do tail atual)
        node->prev = list->tail;
        list->tail->next = node;
        list->tail = node;
    } else {
        // caso 4: insere no meio (imediatamente antes de curr)
        node->next = curr;
        node->prev = curr->prev;
        curr->prev->next = node;
        curr->prev = node;
    }

    list->size++;
    return 1;
}

Team* team_list_find_by_id(const TeamList *list, int id) {
    if (list == NULL) {
        return NULL;
    }

    TeamNode *curr = list->head;
    while (curr != NULL) {
        if (team_id(curr->team) == id) {
            return curr->team;
        }
        curr = curr->next;
    }

    return NULL;
}

int team_list_size(const TeamList *list) {
    if (list == NULL) {
        return 0;
    }
    return list->size;
}

TeamNode* team_list_get_first(const TeamList *list) {
    if (list == NULL) {
        return NULL;
    }
    return list->head;
}

TeamNode* team_list_get_next(const TeamNode *node) {
    if (node == NULL) {
        return NULL;
    }
    return node->next;
}

TeamNode* team_list_get_prev(const TeamNode *node) {
    if (node == NULL) {
        return NULL;
    }
    return node->prev;
}

Team* team_node_get_team(const TeamNode *node) {
    if (node == NULL) {
        return NULL;
    }
    return node->team;
}