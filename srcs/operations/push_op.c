/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_op.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dsaib <dsaib@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 19:55:24 by dsaib             #+#    #+#             */
/*   Updated: 2026/12/09 20:17:25 by dsaib            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	push(t_stack *src, t_stack *dst)
{
	t_node	*node;

	if (!src || !dst || src->size == 0)
		return (0);
	node = src->top;
	src->top = node->next;
	if (src->top)
		src->top->prev = NULL;
	else
		src->bottom = NULL;
	node->prev = NULL;
	node->next = dst->top;
	if (dst->size == 0)
		dst->bottom = node;
	else
		dst->top->prev = node;
	dst->top = node;
	src->size -= 1;
	dst->size += 1;
	return (1);
}

void	pb(t_stack *a, t_stack *b, t_config *cfg)
{
	if (push(a, b))
	{
		write(1, "pb\n", 3);
		if (cfg)
		{
			cfg->pb++;
			cfg->total++;
		}
	}
}

void	pa(t_stack *a, t_stack *b, t_config *cfg)
{
	if (push(b, a))
	{
		write(1, "pa\n", 3);
		if (cfg)
		{
			cfg->pa++;
			cfg->total++;
		}
	}
}
