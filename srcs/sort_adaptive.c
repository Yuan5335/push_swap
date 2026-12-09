/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_adaptive.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aybaassi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 16:28:01 by aybaassi          #+#    #+#             */
/*   Updated: 2026/12/07 16:28:03 by aybaassi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_five(t_data *data)
{
	int	min;

	while (stack_size(data->a) > 3)
	{
		min = find_min(data->a);
		bring_to_top_a(data, min);
		pb(data);
	}
	sort_three(data);
	while (data->b)
		pa(data);
}

void	sort_adaptive(t_data *data, double disorder)
{
	if (disorder < 0.2)
		sort_simple(data);
	else if (disorder < 0.5)
		sort_medium(data);
	else
		sort_complex(data);
}

void	sort_three(t_data *data)
{
	int	max;

	max = find_max(data->a);
	if (data->a->value == max)
		ra(data);
	else if (data->a->next->value == max)
		rra(data);
	if (data->a->value > data->a->next->value)
		sa(data);
}
