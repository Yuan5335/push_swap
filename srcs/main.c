/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aybaassi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 16:27:34 by aybaassi          #+#    #+#             */
/*   Updated: 2026/12/07 16:27:36 by aybaassi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	run(t_data *data, double disorder)
{
	if (data->strategy == ADAPTIVE && stack_size(data->a) <= 3)
		sort_three(data);
	else if (data->strategy == ADAPTIVE && stack_size(data->a) <= 5)
		sort_five(data);
	else if (data->strategy == SIMPLE)
		sort_simple(data);
	else if (data->strategy == MEDIUM)
		sort_medium(data);
	else if (data->strategy == COMPLEX)
		sort_complex(data);
	else
		sort_adaptive(data, disorder);
}

int	main(int argc, char **argv)
{
	t_data	data;
	double	disorder;

	data_init(&data);
	parse_args(argc, argv, &data);
	disorder = compute_disorder(data.a);
	assign_ranks(data.a);
	if (disorder > 0)
		run(&data, disorder);
	if (data.bench)
	{
		print_disorder(disorder);
		print_strategy(data.strategy, disorder);
		print_counts(data.op);
	}
	stack_clear(data.a);
	stack_clear(data.b);
	return (0);
}
