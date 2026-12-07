#include "push_swap.h"
#include "get_next_line.h"
int	ft_strcmp(const char *s1, const char *s2)
{
	size_t	i;

	i = 0;
    if (!s1 || !s2)
        return (0);
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

int	exec_instruction(t_stack *a, t_stack *b, char *line)
{
	if (ft_strcmp(line, "sa\n") == 0)
		swap(a);
	if (ft_strcmp(line, "sb\n") == 0)
		swap(b);
	if (ft_strcmp(line, "ss\n") == 0)
	{
		swap(a);
		swap(b);
	}
	if (ft_strcmp(line, "ra\n") == 0)
		rotate(a);
	if (ft_strcmp(line, "rb\n") == 0)
		rotate(b);
	if (ft_strcmp(line, "rr\n") == 0)
	{
		rotate(a);
		rotate(b);
	}
	if (ft_strcmp(line, "pa\n") == 0)
		push(b, a);
	if (ft_strcmp(line, "pb\n") == 0)
		push(a, b);
	if (ft_strcmp(line, "rra\n") == 0)
		rev_rotate(a);
	if (ft_strcmp(line, "rrb\n") == 0)
		rev_rotate(b);
}
