#include "push_swap.h"
#include <stdio.h>

static void init(t_stack *a, t_stack *b, t_config *cfg)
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


int main(int argc, char **argv)
{
    t_stack		a;
    t_stack		b;
    t_config	cfg;


    if (argc < 2)
	{
        return (0);
	}
	init(&a, &b, &cfg);
	parse_args(argc, argv, &a, &cfg);
	if (a.size == 0)
		return (0);
	assign_index(&a);
	cfg.disorder = compute_disorder(&a);
	sort_complex(&a, &b, &cfg);
	if (cfg.bench != 0)
		print_bench(&cfg);
    free_stack(&a);
	free_stack(&b);
	return (0);
}