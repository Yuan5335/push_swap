/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_bench.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aybaassi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 16:26:49 by aybaassi          #+#    #+#             */
/*   Updated: 2026/12/07 16:26:50 by aybaassi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	put_count(char *name, int n)
{
	ft_putchar_fd(' ', 2);
	ft_putstr_fd(name, 2);
	ft_putstr_fd(": ", 2);
	ft_putnbr_fd(n, 2);
}

void	print_ops(int *op)
{
	ft_putstr_fd("\n[bench]", 2);
	put_count("sa", op[2]);
	put_count("sb", op[3]);
	put_count("ss", op[4]);
	put_count("pa", op[0]);
	put_count("pb", op[1]);
	ft_putstr_fd("\n[bench]", 2);
	put_count("ra", op[5]);
	put_count("rb", op[6]);
	put_count("rr", op[7]);
	put_count("rra", op[8]);
	put_count("rrb", op[9]);
	put_count("rrr", op[10]);
	ft_putstr_fd("\n", 2);
}

void	print_disorder(double disorder)
{
	int	hundredths;

	hundredths = (int)(disorder * 10000);
	ft_putstr_fd("[bench] disorder: ", 2);
	ft_putnbr_fd(hundredths / 100, 2);
	ft_putchar_fd('.', 2);
	if (hundredths % 100 < 10)
		ft_putchar_fd('0', 2);
	ft_putnbr_fd(hundredths % 100, 2);
	ft_putstr_fd("%\n", 2);
}

void	print_strategy(int strategy, double disorder)
{
	ft_putstr_fd("[bench] strategy: ", 2);
	if (strategy == SIMPLE)
		ft_putstr_fd("Simple / O(n^2)", 2);
	else if (strategy == MEDIUM)
		ft_putstr_fd("Medium / O(n\xe2\x88\x9an)", 2);
	else if (strategy == COMPLEX)
		ft_putstr_fd("Complex / O(n log n)", 2);
	else
	{
		ft_putstr_fd("Adaptive / ", 2);
		if (disorder < 0.2)
			ft_putstr_fd("O(n^2)", 2);
		else if (disorder < 0.5)
			ft_putstr_fd("O(n\xe2\x88\x9an)", 2);
		else
			ft_putstr_fd("O(n log n)", 2);
	}
	ft_putstr_fd("\n", 2);
}

void	print_counts(int *op)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (i < 11)
		count += op[i++];
	ft_putstr_fd("[bench] total_ops: ", 2);
	ft_putnbr_fd(count, 2);
	print_ops(op);
}
