// TAD Match: uma partida já disputada, com os mesmos campos do arquivo partidas.csv.
// A partida só guarda os dados lidos do arquivo. Quem atualiza as estatísticas dos
//   times é a apuração, usando as funções de acesso abaixo.

#ifndef MATCH_H
#define MATCH_H

typedef struct match Match;

// Cria uma partida com o id, os ids dos dois times e os gols de cada um.
// Devolve NULL se faltar memória.
// Quem recebe a partida (ou a lista que guarda ela) libera com match_free.
Match *match_create(int id, int team1_id, int team2_id, int goals1, int goals2);

// Devolve o id da partida m.
int match_id(Match *m);

// Devolve o id do primeiro time da partida m.
int match_team1_id(Match *m);

// Devolve o id do segundo time da partida m.
int match_team2_id(Match *m);

// Devolve os gols marcados pelo primeiro time da partida m.
int match_goals1(Match *m);

// Devolve os gols marcados pelo segundo time da partida m.
int match_goals2(Match *m);

// Devolve a diferença de gols da partida m em valor absoluto (sempre >= 0), sem importar
//   quem ganhou. Serve para achar a maior goleada do campeonato.
int match_goal_difference(Match *m);

// Libera a partida m.
void match_free(Match *m);

#endif