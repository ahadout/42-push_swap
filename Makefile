NAME			= push_swap
BONUS_NAME		= checker

CC				= cc
CFLAGS			= -Wall -Wextra -Werror
# add -D BUFFER_SIZE=42 below only if your gnl header has no default value

SRC_DIR			= src
OBJ_DIR			= obj
BONUS_DIR		= bonus
BONUS_OBJ_DIR	= obj_bonus

HEADER			= header/push_swap.h
BONUS_HEADER	= $(BONUS_DIR)/push_swap_checker_bonus.h \
				  $(BONUS_DIR)/get_next_line_bonus.h

SRC_FILES		= main.c \
				  parse_utils.c \
				  parse_inputs.c \
				  validate.c \
				  flags.c \
				  stack.c \
				  stack_init.c \
				  stack_moves.c \
				  ops.c \
				  print_utils.c \
				  rank.c \
				  disorder.c \
				  sort_small.c \
				  sort_simple.c \
				  sort_medium.c \
				  sort_medium_utils.c \
				  sort_complex.c \
				  sort_router.c \
				  bench.c

BONUS_FILES		= checker_bonus.c \
				  get_next_line_bonus.c \
				  get_next_line_utils_bonus.c

OBJ				= $(addprefix $(OBJ_DIR)/, $(SRC_FILES:.c=.o))
BONUS_OBJ		= $(addprefix $(BONUS_OBJ_DIR)/, $(BONUS_FILES:.c=.o))

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADER)
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -I header -c $< -o $@

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(BONUS_OBJ)
	$(CC) $(CFLAGS) $(BONUS_OBJ) -o $(BONUS_NAME)

$(BONUS_OBJ_DIR)/%.o: $(BONUS_DIR)/%.c $(BONUS_HEADER)
	@mkdir -p $(BONUS_OBJ_DIR)
	$(CC) $(CFLAGS) -I $(BONUS_DIR) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR) $(BONUS_OBJ_DIR)

fclean: clean
	rm -f $(NAME) $(BONUS_NAME)

re: fclean all

.PHONY: all bonus clean fclean re