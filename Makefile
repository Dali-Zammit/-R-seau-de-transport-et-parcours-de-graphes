# Compilateur et options
CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -Iinclude -finput-charset=UTF-8 -fexec-charset=UTF-8lea

# Nom de l'exécutable
TARGET = metro

# Dossiers
SRC_DIR = src
OBJ_DIR = obj
INC_DIR = include

# Sources et objets
SRCS = $(SRC_DIR)/main.c \
       $(SRC_DIR)/graph.c \
       $(SRC_DIR)/dijkstra.c \
       $(SRC_DIR)/hash.c \
       $(SRC_DIR)/sort.c

OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

# Règle principale
all: $(TARGET)

# Création de l'exécutable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

# Compilation des fichiers .c en .o
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Création du dossier obj s'il n'existe pas
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Nettoyage
clean:
	rm -rf $(OBJ_DIR) $(TARGET)

.PHONY: all clean
