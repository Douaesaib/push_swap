#include "push_swap.h"

static int  get_max_bit(t_stack *a)
{
	t_node    *curr;
	int        max_indx;
	int        bits;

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

static void    sort_by_bit(t_stack *a, t_stack *b, t_config *cfg, int bit)
{
	int    size;
	int    i;

	size = a->size;
	i = 0;
	while (i < size)
	{
		if (((a->top->index) >> bit) & 1)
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
	int    max_bits;
	int    i;

	if (!a || !b || !a->top || a->size < 2 || is_sorted(a))
		return ;
	max_bits = get_max_bit(a);
	i = 0;
	while (i < max_bits)
	{
		if (is_sorted(a))
			break ;
		sort_by_bit(a, b, cfg, i);
		i++;
	}

}
