# ==============================================================================
# Makefile - Fechando o Campeonato (Estrutura de Dados)
# Ambiente alvo: Linux Ubuntu 22.04 com GCC 11
# ==============================================================================

# Compilador e flags:
# -std=c11: segue o padrão C11 suportado nativamente pelo GCC 11 do ambiente de avaliação.
# -Wall -Wextra: ativa os avisos principais e extras do compilador para evitar bugs silenciosos.
# -g: inclui símbolos de depuração no binário, permitindo inspecionar falhas e vazamentos
#     de memória com ferramentas como GDB e Valgrind.
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -g

# Nome do executável final exigido pela especificação do trabalho
TARGET = campeonato

# Lista de arquivos-fonte e geração automática dos arquivos objeto (.o) correspondentes.
# Compilar cada módulo separadamente em .o evita recompilar todo o projeto quando
# apenas um arquivo .c é modificado.
SRCS = main.c team.c teamList.c match.c matchList.c
OBJS = $(SRCS:.c=.o)

# Alvo padrão executado ao rodar apenas "make"
all: $(TARGET)

# Etapa de linkedição: junta todos os arquivos objeto (.o) no executável final
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Regras de compilação individual com mapeamento explícito dos cabeçalhos (.h).
# Isso garante que, se um .h for alterado, todos os .c que dependem dele sejam recompilados.
main.o: main.c team.h teamList.h match.h matchList.h
	$(CC) $(CFLAGS) -c main.c -o main.o

team.o: team.c team.h
	$(CC) $(CFLAGS) -c team.c -o team.o

teamList.o: teamList.c teamList.h team.h
	$(CC) $(CFLAGS) -c teamList.c -o teamList.o

match.o: match.c match.h
	$(CC) $(CFLAGS) -c match.c -o match.o

matchList.o: matchList.c matchList.h match.h
	$(CC) $(CFLAGS) -c matchList.c -o matchList.o

# Alvo auxiliar para compilar e executar o programa diretamente
run: $(TARGET)
	./$(TARGET)

# Alvo auxiliar para verificar vazamentos de memória (memory leaks) e acessos inválidos
valgrind: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(TARGET)

# Remove os arquivos objeto intermediários, o executável e o CSV gerado na execução
clean:
	rm -f $(OBJS) $(TARGET) classificacao.csv

# Declara alvos que não representam arquivos reais no diretório, evitando conflitos
# caso exista algum arquivo com esses nomes na pasta.
.PHONY: all run valgrind clean