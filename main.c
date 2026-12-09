/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dsaib <dsaib@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 19:23:38 by dsaib             #+#    #+#             */
/*   Updated: 2026/12/09 19:25:30 by dsaib            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	init(t_stack *a, t_stack *b, t_config *cfg)
{
	a->top = NULL;
	a->bottom = NULL;
	a->size = 0;
	b->top = NULL;
	b->bottom = NULL;
	b->size = 0;
	cfg->bench = 0;
	cfg->strategy = 0;
	cfg->disorder = 0.0;
	cfg->total = 0;
	cfg->pa = 0;
	cfg->pb = 0;
	cfg->ra = 0;
	cfg->rb = 0;
	cfg->sa = 0;
	cfg->sb = 0;
	cfg->rra = 0;
	cfg->rrb = 0;
	cfg->rrr = 0;
	cfg->rr = 0;
	cfg->ss = 0;
}

static void	dispatch_sort(t_stack *a, t_stack *b, t_config *cfg)
{
	if (is_sorted(a))
		return ;
	if (a->size == 2)
	{
		if (a->top->index > a->bottom->index)
			sa(a, cfg);
		return ;
	}
	if (cfg->strategy == 1)
		sort_simple(a, b, cfg);
	else if (cfg->strategy == 2)
		sort_medium(a, b, cfg);
	else if (cfg->strategy == 3)
		sort_complex(a, b, cfg);
	else
		sort_adaptive(a, b, cfg);
}

int	main(int argc, char **argv)
{
	t_stack		a;
	t_stack		b;
	t_config	cfg;

	if (argc < 2)
		return (0);
	init(&a, &b, &cfg);
	parse_args(argc, argv, &a, &cfg);
	if (a.size == 0)
	{
		free_stack(&a);
		free_stack(&b);
		return (0);
	}
	assign_index(&a);
	cfg.disorder = compute_disorder(&a);
	dispatch_sort(&a, &b, &cfg);
	if (cfg.bench != 0)
		print_bench(&cfg);
	free_stack(&a);
	free_stack(&b);
	return (0);
}
