#include "match.h"
#include <stdlib.h>

// a struct fica aqui no .c, então só as funções do match.h mexem nos campos
struct match {
    int id;
    int team1_id;
    int team2_id;
    int goals1;
    int goals2;
};

Match *match_create(int id, int team1_id, int team2_id, int goals1, int goals2) {
    Match *m = (Match *)malloc(sizeof(Match));
    if (m == NULL) {
        return NULL;
    }
    m->id = id;
    m->team1_id = team1_id;
    m->team2_id = team2_id;
    m->goals1 = goals1;
    m->goals2 = goals2;
    return m;
}

int match_id(Match *m) {
    return m->id;
}

int match_team1_id(Match *m) {
    return m->team1_id;
}

int match_team2_id(Match *m) {
    return m->team2_id;
}

int match_goals1(Match *m) {
    return m->goals1;
}

int match_goals2(Match *m) {
    return m->goals2;
}

// uso o valor absoluto porque a goleada é medida por quantos gols separam os times,
// e não por quem ganhou
int match_goal_difference(Match *m) {
    int diff = m->goals1 - m->goals2;
    return diff < 0 ? -diff : diff;
}

void match_free(Match *m) {
    free(m);
}