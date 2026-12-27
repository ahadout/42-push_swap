NAME			= push_swap
BONUS_NAME		= checker

CC				= cc
CFLAGS			= -Wall -Wextra -Werror

SRC_DIR			= mandatory
BONUS_DIR		= bonus
OBJ_DIR			= obj
BONUS_OBJ_DIR	= obj_bonus

HEADER			= $(SRC_DIR)/header/push_swap.h
BONUS_HEADER	= $(BONUS_DIR)/header/push_swap_checker.h \
				  $(BONUS_DIR)/header/get_next_line.h

SRC_FILES		= bench.c \
				  disorder.c \
				  flags.c \
				  main.c \
				  ops.c \
				  parse_inputs.c \
				  parse_utils.c \
				  print_utils.c \
				  rank.c \
				  sort_complex.c \
				  sort_medium_utils.c \
				  sort_medium.c \
				  sort_router.c \
				  sort_simple.c \
				  sort_small.c \
				  stack_init.c \
				  stack_moves.c \
				  stack.c \
				  validate.c

BONUS_FILES		= checker_bonus.c \
				  parse_utils_bonus.c \
				  parse_inputs_bonus.c \
				  validate_bonus.c \
				  inputs_bonus.c \
				  stack_bonus.c \
				  stack_init_bonus.c \
				  stack_moves_bonus.c \
				  ops_bonus.c \
				  moves_bonus.c \
				  get_next_line_bonus.c \
				  get_next_line_utils_bonus.c

OBJ				= $(addprefix $(OBJ_DIR)/, $(SRC_FILES:.c=.o))
BONUS_OBJ		= $(addprefix $(BONUS_OBJ_DIR)/, $(BONUS_FILES:.c=.o))

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADER)
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -I $(SRC_DIR)/header -c $< -o $@

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(BONUS_OBJ)
	$(CC) $(CFLAGS) $(BONUS_OBJ) -o $(BONUS_NAME)

$(BONUS_OBJ_DIR)/%.o: $(BONUS_DIR)/%.c $(BONUS_HEADER)
	@mkdir -p $(BONUS_OBJ_DIR)
	$(CC) $(CFLAGS) -I $(BONUS_DIR)/header -c $< -o $@

clean:
	rm -rf $(OBJ_DIR) $(BONUS_OBJ_DIR)

fclean: clean
	rm -f $(NAME) $(BONUS_NAME)

re: fclean all

.PHONY: all bonus clean fclean re