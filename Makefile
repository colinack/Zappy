##
## EPITECH PROJECT, 2025
## zappy
## File description:
## Makefile
##

# Compilateurs
CC_C = gcc
CC_CPP = g++

# Flags
CFLAGS = -Wall -Wextra -g3 -Iinclude -Wno-switch
CPPFLAGS = -Wall -Wextra -std=c++17 -g3 -Iinclude
SANITIZE = -fsanitize=address -fno-omit-frame-pointer -g

# Répertoires
BIN_DIR = bin
OBJ_DIR = .build
AI_ENTRY = AI/src/main.py

# Binaries
SERVER_NAME = $(BIN_DIR)/zappy_server
GUI_NAME = $(BIN_DIR)/zappy_gui
AI_NAME = $(BIN_DIR)/zappy_ai

# Sources
SERVER_SRC = $(wildcard Server/src/**/*.c Server/src/*.c)
GUI_SRC = $(wildcard GUI/src/**/**/*.cpp GUI/src/**/*.cpp GUI/src/*.cpp)

# Objets
SERVER_OBJ = $(patsubst %.c, $(OBJ_DIR)/%.o, $(SERVER_SRC))
GUI_OBJ = $(patsubst %.cpp, $(OBJ_DIR)/%.o, $(GUI_SRC))

# Règle principale
all: $(BIN_DIR) $(OBJ_DIR) zappy_server zappy_gui zappy_ai

# Dossiers
$(BIN_DIR):
	mkdir -p $(BIN_DIR)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Compilation .c → .o
$(OBJ_DIR)/%.o: %.c
	mkdir -p $(dir $@)
	$(CC_C) $(CFLAGS) -c $< -o $@

# Compilation .cpp → .o
$(OBJ_DIR)/%.o: %.cpp
	mkdir -p $(dir $@)
	$(CC_CPP) $(CPPFLAGS) -c $< -o $@

# Binaire serveur
zappy_server: $(SERVER_OBJ)
	$(CC_C) -o $(SERVER_NAME) -lm $^

# Binaire GUI
zappy_gui: $(GUI_OBJ)
	$(CC_CPP) -o $(GUI_NAME) $^ sfml-system sfml-network sfml-graphics sfml-window sfml-audio

# Binaire AI
zappy_ai:
	echo '#!/usr/bin/env python3' > $(AI_NAME)
	echo 'import sys, os' >> $(AI_NAME)
	echo 'import subprocess' >> $(AI_NAME)
	echo 'script_dir = os.path.dirname(os.path.abspath(__file__))' >> $(AI_NAME)
	echo 'ai_script = os.path.join(script_dir, "..", "$(AI_ENTRY)")' >> $(AI_NAME)
	echo 'try:' >> $(AI_NAME)
	echo '    subprocess.run([sys.executable, ai_script] + sys.argv[1:])' >> $(AI_NAME)
	echo 'except KeyboardInterrupt:' >> $(AI_NAME)
	echo '    sys.exit(0)' >> $(AI_NAME)
	chmod +x $(AI_NAME)

# Nettoyage
clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(SERVER_NAME) $(GUI_NAME) $(AI_NAME)
	rm -rf $(BIN_DIR)

re: fclean all