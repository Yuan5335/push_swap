/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op_rev_rotate.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aybaassi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 16:26:00 by aybaassi          #+#    #+#             */
/*   Updated: 2026/12/07 16:26:01 by aybaassi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rra(t_data *data)
{
	rev_rotate(&data->a);
	data->op[8]++;
	ft_putstr_fd("rra\n", 1);
}

void	rrb(t_data *data)
{
	rev_rotate(&data->b);
	data->op[9]++;
	ft_putstr_fd("rrb\n", 1);
}

void	rrr(t_data *data)
{
	rev_rotate(&data->a);
	rev_rotate(&data->b);
	data->op[10]++;
	ft_putstr_fd("rrr\n", 1);
}
