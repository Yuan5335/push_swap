/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_utils_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aybaassi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 16:25:22 by aybaassi          #+#    #+#             */
/*   Updated: 2026/12/07 16:25:24 by aybaassi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

static int	is_op(char *line, char *op)
{
	return (ft_strncmp(line, op, ft_strlen(op) + 1) == 0);
}

static int	apply_push_swap(char *line, t_data *data)
{
	if (is_op(line, "sa\n"))
		swap(&data->a);
	else if (is_op(line, "sb\n"))
		swap(&data->b);
	else if (is_op(line, "ss\n"))
	{
		swap(&data->a);
		swap(&data->b);
	}
	else if (is_op(line, "pa\n"))
		push(&data->b, &data->a);
	else if (is_op(line, "pb\n"))
		push(&data->a, &data->b);
	else
		return (0);
	return (1);
}

static int	apply_rotate(char *line, t_data *data)
{
	if (is_op(line, "ra\n"))
		rotate(&data->a);
	else if (is_op(line, "rb\n"))
		rotate(&data->b);
	else if (is_op(line, "rr\n"))
	{
		rotate(&data->a);
		rotate(&data->b);
	}
	else if (is_op(line, "rra\n"))
		rev_rotate(&data->a);
	else if (is_op(line, "rrb\n"))
		rev_rotate(&data->b);
	else if (is_op(line, "rrr\n"))
	{
		rev_rotate(&data->a);
		rev_rotate(&data->b);
	}
	else
		return (0);
	return (1);
}

int	apply_op(char *line, t_data *data)
{
	return (apply_push_swap(line, data) || apply_rotate(line, data));
}
