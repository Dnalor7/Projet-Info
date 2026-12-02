# Compilateur et options
CC = gcc
CFLAGS = -Wall -Wextra -std=c99

# Nom de l'exécutable
EXEC = crashTech

# Fichiers sources et fichiers objets correspondants
SRC = main.c Year.c age.c csv.c Crash.c
OBJ = $(SRC:.c=.o)

# Règle par défaut : "make" construit l'exécutable
all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) $(OBJ) -o $(EXEC) -lm

# Chaque .c devient un .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# "make clean" supprime les fichiers générés
clean:
	rm -f $(OBJ) $(EXEC)
