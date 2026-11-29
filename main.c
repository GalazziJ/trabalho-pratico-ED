// Programa principal: fecha o campeonato.
// Ele roda do começo ao fim, sem menu, passando por quatro etapas:
//   1. carga: lê times.csv e partidas.csv e guarda tudo em listas encadeadas;
//   2. apuração: percorre as partidas e atualiza as estatísticas dos dois times de cada uma;
//   3. classificação: monta uma nova lista com os times já ordenados;
//   4. relatório: imprime a tabela e o resumo e grava a tabela em classificacao.csv.

#include "team.h"
#include "teamList.h"
#include "match.h"
#include "matchList.h"
#include <stdio.h>

#define TEAMS_FILE "times.csv"
#define MATCHES_FILE "partidas.csv"
#define STANDINGS_FILE "classificacao.csv"

#define LINE_SIZE 256

// largura da coluna do nome na tabela (em caracteres visíveis)
#define NAME_COLUMN 19

// ---------------------------------------------------------------------------
// funções auxiliares de impressão
// ---------------------------------------------------------------------------

// conta quantos caracteres visíveis a string UTF-8 s tem.
// o strlen e o %-15s contam bytes, e um acento como o "õ" de "ESCorpiões" usa 2 bytes.
// os bytes de continuação do UTF-8 sempre têm o formato 10xxxxxx, então não conto eles
static int visible_length(const char *s) {
    int n = 0;
    for (const unsigned char *p = (const unsigned char *)s; *p != '\0'; p++) {
        if ((*p & 0xC0) != 0x80) {
            n++;
        }
    }
    return n;
}

// imprime s e completa com espaços até 'width' caracteres visíveis.
// faço na mão porque o %-15s completaria por bytes e desalinharia a coluna
static void print_padded(const char *s, int width) {
    printf("%s", s);
    for (int i = visible_length(s); i < width; i++) {
        putchar(' ');
    }
}

// escolhe entre singular e plural para a frase não ficar "1 pontos"
static const char *plural(int n, const char *singular, const char *many) {
    return n == 1 ? singular : many;
}

// ---------------------------------------------------------------------------
// etapa 1: carga
// ---------------------------------------------------------------------------

// lê o times.csv e devolve a lista de times (na ordem do arquivo), ou NULL se der erro.
// a primeira linha é o cabeçalho e é ignorada
static TeamList *load_teams(const char *path) {
    FILE *f = fopen(path, "r");
    if (f == NULL) {
        fprintf(stderr, "Erro: não foi possível abrir o arquivo %s\n", path);
        return NULL;
    }

    TeamList *teams = team_list_create();
    if (teams == NULL) {
        fprintf(stderr, "Erro: sem memória para a lista de times\n");
        fclose(f);
        return NULL;
    }

    char line[LINE_SIZE];
    int is_header = 1;
    while (fgets(line, sizeof(line), f) != NULL) {
        if (is_header) {
            is_header = 0;
            continue;
        }

        int id;
        char name[50];
        // o [^\r\n] para o nome antes de qualquer \r ou \n, então arquivo no formato
        // do Windows não deixa lixo no fim do nome. linha vazia ou quebrada é pulada
        if (sscanf(line, "%d,%49[^\r\n]", &id, name) != 2) {
            continue;
        }

        Team *t = team_create(id, name);
        if (t == NULL) {
            fprintf(stderr, "Erro: sem memória para criar um time\n");
            team_list_free(teams, 1);
            fclose(f);
            return NULL;
        }
        if (!team_list_insert_end(teams, t)) {
            fprintf(stderr, "Erro: sem memória para inserir um time\n");
            team_free(t); // o time ainda não está na lista, então libero ele aqui
            team_list_free(teams, 1);
            fclose(f);
            return NULL;
        }
    }

    fclose(f);
    return teams;
}

// lê o partidas.csv e devolve a lista de partidas (na ordem do arquivo), ou NULL se der erro.
// a ordem do arquivo precisa ser mantida: no empate da maior goleada vale a primeira partida
static MatchList *load_matches(const char *path) {
    FILE *f = fopen(path, "r");
    if (f == NULL) {
        fprintf(stderr, "Erro: não foi possível abrir o arquivo %s\n", path);
        return NULL;
    }

    MatchList *matches = match_list_create();
    if (matches == NULL) {
        fprintf(stderr, "Erro: sem memória para a lista de partidas\n");
        fclose(f);
        return NULL;
    }

    char line[LINE_SIZE];
    int is_header = 1;
    while (fgets(line, sizeof(line), f) != NULL) {
        if (is_header) {
            is_header = 0;
            continue;
        }

        int id, team1_id, team2_id, goals1, goals2;
        if (sscanf(line, "%d,%d,%d,%d,%d", &id, &team1_id, &team2_id, &goals1, &goals2) != 5) {
            continue; // linha vazia ou quebrada
        }

        Match *m = match_create(id, team1_id, team2_id, goals1, goals2);
        if (m == NULL) {
            fprintf(stderr, "Erro: sem memória para criar uma partida\n");
            match_list_free(matches);
            fclose(f);
            return NULL;
        }
        if (!match_list_insert_end(matches, m)) {
            fprintf(stderr, "Erro: sem memória para inserir uma partida\n");
            match_free(m); // a partida ainda não está na lista, então libero ela aqui
            match_list_free(matches);
            fclose(f);
            return NULL;
        }
    }

    fclose(f);
    return matches;
}

// ---------------------------------------------------------------------------
// etapa 2: apuração
// ---------------------------------------------------------------------------

// percorre as partidas e atualiza as estatísticas dos dois times de cada uma
static void tally_matches(const TeamList *teams, const MatchList *matches) {
    for (MatchNode *node = match_list_get_first(matches); node != NULL;
         node = match_list_get_next(node)) {
        Match *m = match_node_get_match(node);

        Team *team1 = team_list_find_by_id(teams, match_team1_id(m));
        Team *team2 = team_list_find_by_id(teams, match_team2_id(m));

        // partida com time que não existe (ou um time contra ele mesmo) é ignorada,
        // para não dar erro de ponteiro nulo nem contar o mesmo time duas vezes
        if (team1 == NULL || team2 == NULL || team1 == team2) {
            fprintf(stderr, "Aviso: a partida %d foi ignorada (times inválidos)\n", match_id(m));
            continue;
        }

        // cada time vê a partida do seu ponto de vista: os gols marcados e sofridos
        // do segundo time são os do primeiro, só que invertidos
        team_register_result(team1, match_goals1(m), match_goals2(m));
        team_register_result(team2, match_goals2(m), match_goals1(m));
    }
}

// ---------------------------------------------------------------------------
// etapa 3: classificação
// ---------------------------------------------------------------------------

// monta uma nova lista com os times já apurados, mantida ordenada pela inserção ordenada
// (os critérios de desempate estão no team_list_insert_sorted).
// a lista nova guarda os MESMOS ponteiros da original, não cópias dos times
static TeamList *rank_teams(const TeamList *teams) {
    TeamList *ranking = team_list_create();
    if (ranking == NULL) {
        fprintf(stderr, "Erro: sem memória para a lista de classificação\n");
        return NULL;
    }

    for (TeamNode *node = team_list_get_first(teams); node != NULL;
         node = team_list_get_next(node)) {
        if (!team_list_insert_sorted(ranking, team_node_get_team(node))) {
            fprintf(stderr, "Erro: sem memória para montar a classificação\n");
            team_list_free(ranking, 0); // 0 porque os times pertencem à lista original
            return NULL;
        }
    }

    return ranking;
}

// ---------------------------------------------------------------------------
// etapa 4: relatório
// ---------------------------------------------------------------------------

// imprime a tabela de classificação
static void print_standings(const TeamList *ranking) {
    printf("%-4s%-5s", "Pos", "ID");
    print_padded("Time", NAME_COLUMN);
    printf("%-5s%-4s%-5s%-5s%-5s%-5s%s\n", "V", "E", "D", "GM", "GS", "S", "PG");

    int position = 1;
    for (TeamNode *node = team_list_get_first(ranking); node != NULL;
         node = team_list_get_next(node)) {
        Team *t = team_node_get_team(node);

        printf("%-4d%-5d", position, team_id(t));
        print_padded(team_name(t), NAME_COLUMN);
        printf("%-5d%-4d%-5d%-5d%-5d%-5d%d\n", team_wins(t), team_draws(t), team_losses(t),
               team_goals_scored(t), team_goals_conceded(t), team_goal_difference(t),
               team_points(t));
        position++;
    }
}

// imprime o resumo do campeonato.
// total_matches é o número de partidas do campeonato completo
static void print_summary(const TeamList *ranking, const MatchList *matches, int total_matches) {
    int played = match_list_size(matches);

    printf("\n===== Resumo do campeonato =====\n");
    printf("Partidas disputadas: %d de %d\n", played, total_matches);

    // se ninguém jogou ainda, não tem líder, ataque, defesa nem goleada pra mostrar
    if (played == 0) {
        printf("Nenhuma partida foi disputada ainda.\n");
        return;
    }

    // o primeiro da classificação é o campeão se todas as partidas já foram disputadas,
    // senão ele é só o líder
    Team *leader = team_node_get_team(team_list_get_first(ranking));
    printf("%s: %s (%d %s)\n", played >= total_matches ? "Campeão" : "Líder", team_name(leader),
           team_points(leader), plural(team_points(leader), "ponto", "pontos"));

    // melhor ataque e melhor defesa: percorro a classificação em ordem e só troco quando
    // o time é ESTRITAMENTE melhor. assim, num empate, fica o mais bem classificado
    Team *best_attack = leader;
    Team *best_defense = leader;
    for (TeamNode *node = team_list_get_next(team_list_get_first(ranking)); node != NULL;
         node = team_list_get_next(node)) {
        Team *t = team_node_get_team(node);
        if (team_goals_scored(t) > team_goals_scored(best_attack)) {
            best_attack = t;
        }
        if (team_goals_conceded(t) < team_goals_conceded(best_defense)) {
            best_defense = t;
        }
    }
    printf("Melhor ataque: %s (%d %s)\n", team_name(best_attack), team_goals_scored(best_attack),
           plural(team_goals_scored(best_attack), "gol marcado", "gols marcados"));
    printf("Melhor defesa: %s (%d %s)\n", team_name(best_defense),
           team_goals_conceded(best_defense),
           plural(team_goals_conceded(best_defense), "gol sofrido", "gols sofridos"));

    // maior goleada: percorro as partidas na ordem do arquivo e só troco quando a diferença
    // é ESTRITAMENTE maior. assim, num empate, fica a primeira partida do arquivo
    Match *biggest = NULL;
    for (MatchNode *node = match_list_get_first(matches); node != NULL;
         node = match_list_get_next(node)) {
        Match *m = match_node_get_match(node);

        // só considero partidas com os dois times válidos, igual na apuração
        Team *team1 = team_list_find_by_id(ranking, match_team1_id(m));
        Team *team2 = team_list_find_by_id(ranking, match_team2_id(m));
        if (team1 == NULL || team2 == NULL || team1 == team2) {
            continue;
        }

        if (biggest == NULL || match_goal_difference(m) > match_goal_difference(biggest)) {
            biggest = m;
        }
    }
    if (biggest != NULL) {
        printf("Maior goleada: %s %d x %d %s\n",
               team_name(team_list_find_by_id(ranking, match_team1_id(biggest))),
               match_goals1(biggest), match_goals2(biggest),
               team_name(team_list_find_by_id(ranking, match_team2_id(biggest))));
    }
}

// grava a tabela em classificacao.csv, com cabeçalho e uma linha por time, na ordem da
// classificação. devolve 1 se deu certo e 0 se não conseguiu gravar
static int save_standings(const TeamList *ranking, const char *path) {
    FILE *f = fopen(path, "w");
    if (f == NULL) {
        fprintf(stderr, "Erro: não foi possível criar o arquivo %s\n", path);
        return 0;
    }

    fprintf(f, "Pos,ID,Time,V,E,D,GM,GS,S,PG\n");

    int position = 1;
    for (TeamNode *node = team_list_get_first(ranking); node != NULL;
         node = team_list_get_next(node)) {
        Team *t = team_node_get_team(node);

        fprintf(f, "%d,%d,%s,%d,%d,%d,%d,%d,%d,%d\n", position, team_id(t), team_name(t),
                team_wins(t), team_draws(t), team_losses(t), team_goals_scored(t),
                team_goals_conceded(t), team_goal_difference(t), team_points(t));
        position++;
    }

    fclose(f);
    return 1;
}

// ---------------------------------------------------------------------------
// programa principal
// ---------------------------------------------------------------------------

int main(void) {
    // etapa 1: carga
    TeamList *teams = load_teams(TEAMS_FILE);
    if (teams == NULL) {
        return 1;
    }
    MatchList *matches = load_matches(MATCHES_FILE);
    if (matches == NULL) {
        team_list_free(teams, 1);
        return 1;
    }
    if (team_list_size(teams) == 0) {
        fprintf(stderr, "Erro: nenhum time encontrado em %s\n", TEAMS_FILE);
        match_list_free(matches);
        team_list_free(teams, 1);
        return 1;
    }

    // etapa 2: apuração
    tally_matches(teams, matches);

    // etapa 3: classificação
    TeamList *ranking = rank_teams(teams);
    if (ranking == NULL) {
        match_list_free(matches);
        team_list_free(teams, 1);
        return 1;
    }

    // etapa 4: relatório
    // em um turno de pontos corridos, cada time joga contra todos os outros uma vez,
    // então o total de partidas é n * (n - 1) / 2 (45 partidas com 10 times)
    int n = team_list_size(teams);
    int total_matches = n * (n - 1) / 2;

    print_standings(ranking);
    print_summary(ranking, matches, total_matches);
    int status = save_standings(ranking, STANDINGS_FILE) ? 0 : 1;

    // libero tudo. a lista da classificação usa os mesmos ponteiros da lista de times,
    // então só a lista de times libera os Team (flag 1); a da classificação libera só os nós (flag 0)
    team_list_free(ranking, 0);
    team_list_free(teams, 1);
    match_list_free(matches);

    return status;
}