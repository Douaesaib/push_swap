/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap_op.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dsaib <dsaib@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 20:44:54 by dsaib             #+#    #+#             */
/*   Updated: 2026/12/09 20:45:50 by dsaib            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	swap(t_stack *s)
{
	int	tempvalue;
	int	tempindex;

	if (!s || s->size < 2)
		return (0);
	tempvalue = s->top->value;
	tempindex = s->top->index;
	s->top->value = s->top->next->value;
	s->top->index = s->top->next->index;
	s->top->next->value = tempvalue;
	s->top->next->index = tempindex;
	return (1);
}

void	sa(t_stack *a, t_config *cfg)
{
	if (swap(a))
	{
		write(1, "sa\n", 3);
		if (cfg)
		{
			cfg->sa++;
			cfg->total++;
		}
	}
}

void	sb(t_stack *b, t_config *cfg)
{
	if (swap(b))
	{
		write(1, "sb\n", 3);
		if (cfg)
		{
			cfg->sb++;
			cfg->total++;
		}
	}
}

void	ss(t_stack *a, t_stack *b, t_config *cfg)
{
	int	s_a;
	int	s_b;

	s_a = swap(a);
	s_b = swap(b);
	if (s_a || s_b)
	{
		write(1, "ss\n", 3);
		if (cfg)
		{
			cfg->ss++;
			cfg->total++;
		}
	}
}
