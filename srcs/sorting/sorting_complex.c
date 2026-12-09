/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sorting_complex.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dsaib <dsaib@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 17:49:15 by dsaib             #+#    #+#             */
/*   Updated: 2026/12/09 18:56:13 by dsaib            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_max_bit(t_stack *a)
{
	t_node	*curr;
	int		max_indx;
	int		bits;

	bits = 0;
	curr = a->top;
	max_indx = curr->index;
	while (curr)
	{
		if (curr->index > max_indx)
			max_indx = curr->index;
		curr = curr->next;
	}
	while ((max_indx >> bits) > 0)
		bits++;
	return (bits);
}

static int	has_mixed_bits(t_stack *a, int bit)
{
	t_node	*curr;
	int		has_zero;
	int		has_one;

	has_zero = 0;
	has_one = 0;
	curr = a->top;
	while (curr)
	{
		if (((curr->index >> bit) & 1) == 1)
			has_one = 1;
		else
			has_zero = 1;
		if (has_zero && has_one)
			return (1);
		curr = curr->next;
	}
	return (0);
}

static void	sort_by_bit(t_stack *a, t_stack *b, t_config *cfg, int bit)
{
	int	size;
	int	i;

	if (!has_mixed_bits(a, bit))
		return ;
	size = a->size;
	i = 0;
	while (i < size)
	{
		if (((a->top->index >> bit) & 1) == 1)
			ra(a, cfg);
		else
			pb(a, b, cfg);
		i++;
	}
	while (b->size > 0)
		pa(a, b, cfg);
}

void	sort_complex(t_stack *a, t_stack *b, t_config *cfg)
{
	int	max_bits;
	int	i;

	if (!a || !b || !a->top || a->size < 2 || is_sorted(a))
		return ;
	max_bits = get_max_bit(a);
	i = 0;
	while (i < max_bits)
	{
		sort_by_bit(a, b, cfg, i);
		if (is_sorted(a) && b->size == 0)
			break ;
		i++;
	}
}
