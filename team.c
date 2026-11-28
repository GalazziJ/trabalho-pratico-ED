#include "team.h"
#include <stdlib.h>
#include <string.h>

#define NAME_SIZE 50

// a struct fica aqui no .c, então só as funções do team.h mexem nos campos
struct team {
    int id;
    char name[NAME_SIZE];
    int wins;
    int draws;
    int losses;
    int goals_scored;
    int goals_conceded;
};

Team *team_create(int id, const char *name) {
    Team *t = (Team *)malloc(sizeof(Team));
    if (t == NULL) {
        return NULL;
    }
    t->id = id;
    // o strncpy não coloca o '\0' sozinho quando o nome enche o vetor, então coloco na mão
    strncpy(t->name, name, NAME_SIZE - 1);
    t->name[NAME_SIZE - 1] = '\0';
    t->wins = 0;
    t->draws = 0;
    t->losses = 0;
    t->goals_scored = 0;
    t->goals_conceded = 0;
    return t;
}

int team_id(Team *t) {
    return t->id;
}

const char *team_name(Team *t) {
    return t->name;
}

int team_wins(Team *t) {
    return t->wins;
}

int team_draws(Team *t) {
    return t->draws;
}

int team_losses(Team *t) {
    return t->losses;
}

int team_goals_scored(Team *t) {
    return t->goals_scored;
}

int team_goals_conceded(Team *t) {
    return t->goals_conceded;
}

void team_register_result(Team *t, int goals_scored, int goals_conceded) {
    // os gols entram sempre, não importa o resultado
    t->goals_scored += goals_scored;
    t->goals_conceded += goals_conceded;

    // depois vejo se foi vitória, empate ou derrota
    if (goals_scored > goals_conceded) {
        t->wins++;
    } else if (goals_scored == goals_conceded) {
        t->draws++;
    } else {
        t->losses++;
    }
}

// o saldo não é guardado, é calculado na hora com os gols marcados e sofridos
int team_goal_difference(Team *t) {
    return t->goals_scored - t->goals_conceded;
}

// os pontos também são calculados na hora: 3 por vitória e 1 por empate (derrota vale 0)
int team_points(Team *t) {
    return 3 * t->wins + t->draws;
}

void team_free(Team *t) {
    free(t);
}