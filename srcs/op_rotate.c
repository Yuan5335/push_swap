/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op_rotate.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aybaassi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 16:26:11 by aybaassi          #+#    #+#             */
/*   Updated: 2026/12/07 16:26:12 by aybaassi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ra(t_data *data)
{
	rotate(&data->a);
	data->op[5]++;
	ft_putstr_fd("ra\n", 1);
}

void	rb(t_data *data)
{
	rotate(&data->b);
	data->op[6]++;
	ft_putstr_fd("rb\n", 1);
}

void	rr(t_data *data)
{
	rotate(&data->a);
	rotate(&data->b);
	data->op[7]++;
	ft_putstr_fd("rr\n", 1);
}
