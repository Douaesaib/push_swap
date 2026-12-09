/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sorting_simple.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dsaib <dsaib@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 17:49:42 by dsaib             #+#    #+#             */
/*   Updated: 2026/12/09 19:02:56 by dsaib            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	move_value(t_stack *a, int pos, t_config *cfg)
{
	int	steps;

	steps = 0;
	if (pos <= a->size / 2)
	{
		while (pos > 0)
		{
			ra(a, cfg);
			pos--;
		}
	}
	else
	{
		steps = a->size - pos;
		while (steps > 0)
		{
			rra(a, cfg);
			steps--;
		}
	}
}

int	get_min_indx(t_stack *a, int target)
{
	int		pos;
	t_node	*current;

	pos = 0;
	current = a->top;
	while (current)
	{
		if (current->index == target)
			return (pos);
		current = current->next;
		pos++;
	}
	return (-1);
}

void	sort_three(t_stack *a, t_config *cfg)
{
	int	first;
	int	second;
	int	third;

	first = a->top->index;
	second = a->top->next->index;
	third = a->bottom->index;
	if (first > second && first > third)
		ra(a, cfg);
	else if (second > first && second > third)
		rra(a, cfg);
	if (a->top->index > a->top->next->index)
		sa(a, cfg);
}

void	sort_simple(t_stack *a, t_stack *b, t_config *cfg)
{
	int	target;
	int	pos;

	if (!a || !b || a->size < 2 || is_sorted(a))
		return ;
	target = 0;
	pos = 0;
	if (a->size == 2)
	{
		if (a->top->index > a->bottom->index)
			sa(a, cfg);
		return ;
	}
	while (a->size > 3)
	{
		pos = get_min_indx(a, target);
		move_value(a, pos, cfg);
		pb(a, b, cfg);
		target++;
	}
	sort_three(a, cfg);
	while (b->size > 0)
		pa(a, b, cfg);
}
