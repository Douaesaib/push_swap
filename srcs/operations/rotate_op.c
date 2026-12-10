/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate_op.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dsaib <dsaib@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 20:44:18 by dsaib             #+#    #+#             */
/*   Updated: 2026/12/09 20:44:22 by dsaib            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	rotate(t_stack *stack)
{
	t_node	*first;

	if (!stack || stack->size < 2)
		return (0);
	else
	{
		first = stack->top;
		stack->top = first->next;
		stack->top->prev = NULL;
		stack->bottom->next = first;
		first->prev = stack->bottom;
		first->next = NULL;
		stack->bottom = first;
		return (1);
	}
}

void	ra(t_stack *a, t_config *cfg)
{
	if (rotate(a))
	{
		write(1, "ra\n", 3);
		if (cfg)
		{
			cfg->ra++;
			cfg->total++;
		}
	}
}

void	rb(t_stack *b, t_config *cfg)
{
	if (rotate(b))
	{
		write(1, "rb\n", 3);
		if (cfg)
		{
			cfg->rb++;
			cfg->total++;
		}
	}
}

void	rr(t_stack *a, t_stack *b, t_config *cfg)
{
	int	r_a;
	int	r_b;

	r_a = rotate(a);
	r_b = rotate(b);
	if (r_a || r_b)
	{
		write(1, "rr\n", 3);
		if (cfg)
		{
			cfg->rr++;
			cfg->total++;
		}
	}
}
