/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sorting_adaptive.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dsaib <dsaib@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 17:48:52 by dsaib             #+#    #+#             */
/*   Updated: 2026/12/09 18:55:34 by dsaib            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

double	compute_disorder(t_stack *a)
{
	long	mistakes;
	long	total_pairs;
	t_node	*i;
	t_node	*j;

	if (!a || a->size < 2)
		return (0.0);
	i = a->top;
	mistakes = 0;
	total_pairs = 0;
	while (i)
	{
		j = i->next;
		while (j)
		{
			total_pairs++;
			if (i->index > j->index)
				mistakes++;
			j = j->next;
		}
		i = i->next;
	}
	return ((double)mistakes / (double)total_pairs);
}

void	sort_adaptive(t_stack *a, t_stack *b, t_config *cfg)
{
	double	disorder;

	if (!a || a->size < 2 || is_sorted(a))
		return ;
	if (a->size <= 5)
	{
		sort_simple(a, b, cfg);
		return ;
	}
	disorder = compute_disorder(a);
	if (disorder < 0.2)
		sort_simple(a, b, cfg);
	else if (disorder < 0.5)
		sort_medium(a, b, cfg);
	else
		sort_complex(a, b, cfg);
}
