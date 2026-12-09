/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sorting_medium.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dsaib <dsaib@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 17:50:04 by dsaib             #+#    #+#             */
/*   Updated: 2026/12/09 19:01:15 by dsaib            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	push_chunks_to_b(t_stack *a, t_stack *b, t_config *cfg, int range)
{
	int	i;

	i = 0;
	while (a->size > 0)
	{
		if (a->top->index <= i)
		{
			pb(a, b, cfg);
			rb(b, cfg);
			i++;
		}
		else if (a->top->index <= (i + range))
		{
			pb(a, b, cfg);
			i++;
		}
		else
			ra(a, cfg);
	}
}

static int	find_index_pos(t_stack *b, int target)
{
	int		i;
	t_node	*node;

	i = 0;
	node = b->top;
	while (node)
	{
		if (node->index == target)
			return (i);
		i++;
		node = node->next;
	}
	return (-1);
}

static void	push_back_to_a(t_stack *a, t_stack *b, t_config *cfg)
{
	int	pos;

	while (b->size > 0)
	{
		pos = find_index_pos(b, b->size - 1);
		if (pos == -1)
			return ;
		if (pos <= b->size / 2)
		{
			while (pos--)
				rb(b, cfg);
		}
		else
		{
			pos = b->size - pos;
			while (pos--)
				rrb(b, cfg);
		}
		pa(a, b, cfg);
	}
}

void	sort_medium(t_stack *a, t_stack *b, t_config *cfg)
{
	int	range;

	if (!a || !b || a->size < 2 || is_sorted(a))
		return ;
	range = (ft_sqrt(a->size) * 3) / 2;
	push_chunks_to_b(a, b, cfg, range);
	push_back_to_a(a, b, cfg);
}
