/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aybaassi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 16:22:36 by aybaassi          #+#    #+#             */
/*   Updated: 2026/12/07 16:23:41 by aybaassi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <stdlib.h>
# include <limits.h>

# include "libft.h"

# define ADAPTIVE 0
# define SIMPLE 1
# define MEDIUM 2
# define COMPLEX 3

typedef struct s_stack
{
	int				value;
	int				index;
	struct s_stack	*next;
}	t_stack;

typedef struct s_data
{
	t_stack	*a;
	t_stack	*b;
	int		op[11];
	int		strategy;
	int		bench;
}	t_data;

/* parse.c */
void	parse_args(int argc, char **argv, t_data *data);
void	free_split(char **strs);

/* parse_utils.c */
int		is_number(char *nbr);
int		is_dup(t_stack *a, int n);
long	ft_atol(char *str);
void	error_exit(t_stack *a);
void	split_error(char **pieces, t_stack **a);

/* stack_utils.c */
t_stack	*stack_new(int n);
t_stack	*stack_last(t_stack *lst);
void	stack_add_back(t_stack **lst, t_stack *new);
int		stack_size(t_stack *lst);
void	stack_clear(t_stack *lst);

/* helpers.c */
void	data_init(t_data *data);
double	compute_disorder(t_stack *a);
void	assign_ranks(t_stack *a);
int		square_root(int n);

/* sort_simple.c */
void	sort_simple(t_data *data);
int		find_min(t_stack *a);
void	bring_to_top_a(t_data *data, int min);
int		find_pos(t_stack *a, int value);
void	sort_three(t_data *data);

/* sort_medium.c */
void	sort_medium(t_data *data);
int		find_max(t_stack *a);
void	bring_to_top_b(t_data *data, int max);

/* sort_complex.c */
void	sort_complex(t_data *data);

/* sort_adaptive.c */
void	sort_adaptive(t_data *data, double disorder);
void	sort_five(t_data *data);

/* print_bench.c */
void	print_counts(int *op);
void	print_strategy(int strategy, double disorder);
void	print_disorder(double disorder);
void	print_ops(int *op);

/* moves.c */
void	push(t_stack **src, t_stack **dst);
void	swap(t_stack **node);
void	rotate(t_stack **node);
void	rev_rotate(t_stack **node);

/* op_rev_rotate.c */
void	rra(t_data *data);
void	rrb(t_data *data);
void	rrr(t_data *data);

/* op_rotate.c */
void	ra(t_data *data);
void	rb(t_data *data);
void	rr(t_data *data);

/* op_push_swap.c */
void	pa(t_data *data);
void	pb(t_data *data);
void	sa(t_data *data);
void	sb(t_data *data);
void	ss(t_data *data);

#endif
