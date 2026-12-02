#include "push_swap.h"

int is_sorted(t_stack *a)
{
    t_node  *current;

    if (!a || a->size < 0 || !a->top)
        return (1);
    current = a->top;
    while (current->next)
    {
        if (current->index > current->next->index)
            return (0);
        current = current->next;
    }
    return (1);
}