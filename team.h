// TAD Team: um time do campeonato, com identificação e estatísticas acumuladas.
// Saldo de gols e pontos ganhos não são guardados: são sempre calculados a partir
//   das estatísticas (V, E, D, GM e GS), assim nunca ficam inconsistentes com elas.

#ifndef TEAM_H
#define TEAM_H

typedef struct team Team;

// Cria um time com o id e o nome recebidos. As 5 estatísticas (vitórias, empates,
//   derrotas, gols marcados e gols sofridos) começam zeradas.
// Devolve NULL se faltar memória.
// Quem recebe o time (ou a lista que guarda ele) libera com team_free.
Team *team_create(int id, const char *name);

// Devolve o id do time t.
int team_id(Team *t);

// Devolve o nome do time t (só para leitura).
const char *team_name(Team *t);

// Devolve o número de vitórias do time t.
int team_wins(Team *t);

// Devolve o número de empates do time t.
int team_draws(Team *t);

// Devolve o número de derrotas do time t.
int team_losses(Team *t);

// Devolve o número de gols marcados pelo time t.
int team_goals_scored(Team *t);

// Devolve o número de gols sofridos pelo time t.
int team_goals_conceded(Team *t);

// Registra no time t o resultado de uma partida, do ponto de vista dele: soma os gols
//   marcados e sofridos e conta uma vitória, um empate ou uma derrota.
// Deve ser chamada uma vez para cada time da partida (com os gols invertidos no segundo).
void team_register_result(Team *t, int goals_scored, int goals_conceded);

// Devolve o saldo de gols do time t (gols marcados - gols sofridos).
int team_goal_difference(Team *t);

// Devolve os pontos ganhos pelo time t (3 por vitória + 1 por empate).
int team_points(Team *t);

// Libera o time t.
void team_free(Team *t);

#endif