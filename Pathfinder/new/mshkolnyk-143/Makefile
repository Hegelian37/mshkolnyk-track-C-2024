BINARY = pathfinder

CC = clang
CFLAGS = -std=c11 -Wall -Wextra -Werror -Wpedantic

SRC_DIR = src
INC_DIR = -Iinc
OBJ_DIR = obj

LIBMX_DIR = ./libmx
LIBMX = $(LIBMX_DIR)/libmx.a

SRC = $(wildcard $(SRC_DIR)/*.c)
OBJ = $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

all: $(BINARY)

$(BINARY): $(OBJ) $(LIBMX)
	@$(CC) $(CFLAGS) $(OBJ) $(LIBMX) -o $(BINARY)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	@$(CC) $(CFLAGS) $(INC_DIR) -c $< -o $@

$(LIBMX):
	@$(MAKE) -C $(LIBMX_DIR) --silent

clean:
	@rm -rf $(OBJ_DIR)
	@$(MAKE) -C $(LIBMX_DIR) clean --silent

uninstall: clean
	@rm -f $(BINARY)
	@$(MAKE) -C $(LIBMX_DIR) uninstall --silent

reinstall: uninstall all

