/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moves.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aybaassi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 16:25:48 by aybaassi          #+#    #+#             */
/*   Updated: 2026/12/07 16:25:50 by aybaassi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	push(t_stack **src, t_stack **dst)
{
	t_stack	*node;

	if (!*src)
		return ;
	node = *src;
	*src = node->next;
	node->next = *dst;
	*dst = node;
}

void	swap(t_stack **node)
{
	t_stack	*first;
	t_stack	*second;

	if (!*node || !(*node)->next)
		return ;
	first = *node;
	second = (*node)->next;
	*node = second;
	first->next = second->next;
	second->next = first;
}

void	rotate(t_stack **node)
{
	t_stack	*head;
	t_stack	*tail;

	if (!*node || !(*node)->next)
		return ;
	head = *node;
	tail = stack_last(*node);
	*node = head->next;
	tail->next = head;
	head->next = NULL;
}

void	rev_rotate(t_stack **node)
{
	t_stack	*tail;
	t_stack	*new_tail;

	if (!*node || !(*node)->next)
		return ;
	new_tail = *node;
	while (new_tail->next->next)
		new_tail = new_tail->next;
	tail = new_tail->next;
	tail->next = *node;
	*node = tail;
	new_tail->next = NULL;
}
