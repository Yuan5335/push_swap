/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aybaassi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 16:27:21 by aybaassi          #+#    #+#             */
/*   Updated: 2026/12/07 16:27:23 by aybaassi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	bring_to_top_b(t_data *data, int max)
{
	int	size;
	int	pos;

	size = stack_size(data->b);
	pos = find_pos(data->b, max);
	while (data->b->value != max)
	{
		if (pos <= size / 2)
			rb(data);
		else
			rrb(data);
	}
}

int	find_max(t_stack *a)
{
	int	max;

	max = a->value;
	while (a)
	{
		if (max < a->value)
			max = a->value;
		a = a->next;
	}
	return (max);
}

static void	sort_medium1(t_data *data, int chunksize)
{
	int	limit;

	limit = chunksize;
	while (data->a)
	{
		if (data->a->index < limit)
		{
			pb(data);
			if (data->b->index < limit - (chunksize / 2))
				rb(data);
		}
		else
			ra(data);
		if (stack_size(data->b) == limit)
			limit += chunksize;
	}
}

static void	sort_medium2(t_data *data)
{
	int	max;

	while (data->b)
	{
		max = find_max(data->b);
		bring_to_top_b(data, max);
		pa(data);
	}
}

void	sort_medium(t_data *data)
{
	int	chunksize;

	chunksize = 28 * square_root(stack_size(data->a)) / 10;
	sort_medium1(data, chunksize);
	sort_medium2(data);
}
