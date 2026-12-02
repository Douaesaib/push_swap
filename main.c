#include "push_swap.h"
#include <stdio.h>

static	void init(t_stack *a, t_stack *b, t_config *cfg)
{
	a->top = NULL;
	a->bottom = NULL;
	a->size = 0;
	b->top = NULL;
	b->bottom = NULL;
	b->size = 0;
	cfg->bench = 0;
	cfg->strategy = 0;

}

int main(int argc, char **argv)
{
    t_stack		a;
    t_stack		b;
    t_config	cfg;
	int			start;


    if (argc < 2)
	{
		write(1,"!\n",2);
        return (0);
	}

	init(&a, &b, &cfg);
	start = parse_flags(argc, argv, &cfg);
	if (start == -1)
		error_exit(NULL, NULL);
	if (start >= argc)
		return (0);
	parse_args(argc, argv, start, &a);
	assign_index(&a);
	sort_adaptive(&a, &b, &cfg);
	/*t_node *node;
	node = a.top;
	while (node)
	{
		printf("\nindex :%d | Value : %d\n", node->index, node->value);
	 	node = node->next;
	}*/
    free_stack(&a);
	free_stack(&b);
	return (0);
}