NAME	= push_swap
CC		= cc
CFLAGS	= -Wall -Wextra -Werror
INC = -Iincludes -Ilibft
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

all: $(NAME)

$(NAME): $(OBJS) libft/libft.a
	$(CC) $(CFLAGS) $^ -o $(NAME)

%.o: %.c includes/push_swap.h libft/libft.h
	$(CC) $(INC) $(CFLAGS) -c $< -o $@

libft/libft.a:
	$(MAKE) -C libft

clean:
	$(MAKE) -C libft clean
	rm -f $(OBJS)

fclean: clean
	$(MAKE) -C libft fclean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
