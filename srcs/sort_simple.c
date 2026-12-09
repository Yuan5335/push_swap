/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aybaassi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 16:27:09 by aybaassi          #+#    #+#             */
/*   Updated: 2026/12/07 16:27:11 by aybaassi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	find_pos(t_stack *a, int value)
{
	int	i;

	i = 0;
	while (a)
	{
		if (a->value == value)
			return (i);
		i++;
		a = a->next;
	}
	return (0);
}

void	bring_to_top_a(t_data *data, int min)
{
	int	size;
	int	pos;

	size = stack_size(data->a);
	pos = find_pos(data->a, min);
	while (data->a->value != min)
	{
		if (pos <= size / 2)
			ra(data);
		else
			rra(data);
	}
}

int	find_min(t_stack *a)
{
	int	min;

	min = a->value;
	while (a)
	{
		if (min > a->value)
			min = a->value;
		a = a->next;
	}
	return (min);
}

void	sort_simple(t_data *data)
{
	int	min;

	while (data->a)
	{
		min = find_min(data->a);
		while (data->a->value != min)
			ra(data);
		pb(data);
	}
	while (data->b)
		pa(data);
}
