NAME	= push_swap
CC		= cc
CFLAGS	= -Wall -Wextra -Werror

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a
INC = -Iincludes -I$(LIBFT_DIR) -IGNL

SRCS	= srcs/helpers.c  \
	srcs/main.c  \
	srcs/moves.c  \
	srcs/op_push_swap.c  \
	srcs/op_rev_rotate.c  \
	srcs/op_rotate.c  \
	srcs/parse.c  \
	srcs/parse_utils.c  \
	srcs/print_bench.c  \
	srcs/sort_adaptive.c  \
	srcs/sort_complex.c  \
	srcs/sort_medium.c  \
	srcs/sort_simple.c  \
	srcs/stack_utils.c
OBJS	= $(SRCS:.c=.o)

BONUS = checker
BONUS_SRCS = srcs/checker_bonus.c \
	srcs/checker_utils_bonus.c \
	GNL/get_next_line.c \
	GNL/get_next_line_utils.c \
	srcs/parse.c \
	srcs/parse_utils.c \
	srcs/stack_utils.c \
	srcs/moves.c \
	srcs/helpers.c
BONUS_OBJS = $(BONUS_SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $^ -o $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

bonus: $(BONUS)

$(BONUS): $(BONUS_OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $^ -o $@

%.o: %.c includes/push_swap.h libft/libft.h GNL/get_next_line.h
	$(CC) $(INC) $(CFLAGS) -c $< -o $@

clean:
	$(MAKE) -C libft clean
	rm -f $(OBJS) $(BONUS_OBJS)

fclean: clean
	$(MAKE) -C libft fclean
	rm -f $(NAME) $(BONUS)

re: fclean all

.PHONY: all clean fclean re bonus
