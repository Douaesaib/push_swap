#include "push_swap.h"

static  void    parse_tokens(char **split, t_stack *a)
{
    int		j;
    long	num;
	t_node	*node;

	j = 0;
	while (split[j])
	{
		if (is_valid_num(split[j]) == 0)
			error_exit(split, a);
		num = ft_atol(split[j]);
		if (num < -2147483648 || num > 2147483647)
			error_exit(split, a);
		if (is_duplicate(a, num) == 1)
			error_exit(split, a);
		node = new_node(num);
		if (!node)
			error_exit(split, a);
		add_back(a, node);
		j++;
	}
}

void	parse_args(int argc, char **argv, int start, t_stack *a)
{
	int		i;
	char	**split;

	i = start;
	while (i < argc)
	{
		split = ft_split(argv[i], ' ');
		if (!split || !split[0])
			error_exit(split, a);
		parse_tokens(split, a);
		free_split(split);
		i++;
	}
}