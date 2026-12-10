/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rev_rotate_op.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dsaib <dsaib@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 20:43:40 by dsaib             #+#    #+#             */
/*   Updated: 2026/12/09 20:43:41 by dsaib            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	rev_rotate(t_stack *stack)
{
	t_node	*last;

	if (!stack || stack->size < 2)
		return (0);
	else
	{
		last = stack->bottom;
		stack->bottom = last->prev;
		last->prev = NULL;
		last->next = stack->top;
		stack->bottom->next = NULL;
		stack->top->prev = last;
		stack->top = last;
		return (1);
	}
}

void	rra(t_stack *a, t_config *cfg)
{
	if (rev_rotate(a))
	{
		write(1, "rra\n", 4);
		if (cfg)
		{
			cfg->rra++;
			cfg->total++;
		}
	}
}

void	rrb(t_stack *b, t_config *cfg)
{
	if (rev_rotate(b))
	{
		write(1, "rrb\n", 4);
		if (cfg)
		{
			cfg->rrb++;
			cfg->total++;
		}
	}
}

void	rrr(t_stack *a, t_stack *b, t_config *cfg)
{
	int	rr_a;
	int	rr_b;

	rr_a = rev_rotate(a);
	rr_b = rev_rotate(b);
	if (rr_a || rr_b)
	{
		write(1, "rrr\n", 3);
		if (cfg)
		{
			cfg->rrr++;
			cfg->total++;
		}
	}
}
