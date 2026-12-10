/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dsaib <dsaib@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 19:42:13 by dsaib             #+#    #+#             */
/*   Updated: 2026/12/09 19:51:19 by dsaib            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "get_next_line.h"

static void	init_stacks(t_stack *a, t_stack *b)
{
	a->top = NULL;
	a->bottom = NULL;
	a->size = 0;
	b->top = NULL;
	b->bottom = NULL;
	b->size = 0;
}

static void	add_checker_num(char *str, char **split, t_stack *a)
{
	t_node	*node;
	long	n;

	if (!is_valid_num(str))
		error_exit(split, a);
	n = ft_atol(str);
	if (n < -2147483648 || n > 2147483647 || is_duplicate(a, n))
		error_exit(split, a);
	node = new_node(n);
	if (!node)
		error_exit(split, a);
	add_back(a, node);
}

static void	parse_checker_args(int argc, char **argv, t_stack *a)
{
	int		i;
	int		j;
	char	**split;

	i = 1;
	while (i < argc)
	{
		split = ft_split(argv[i], ' ');
		if (!split || !split[0])
			error_exit(split, a);
		j = 0;
		while (split[j])
		{
			add_checker_num(split[j], split, a);
			j++;
		}
		free_split(split);
		i++;
	}
}

int	main(int argc, char **argv)
{
	t_stack	a;
	t_stack	b;
	int		res;

	if (argc < 2)
		return (0);
	init_stacks(&a, &b);
	parse_checker_args(argc, argv, &a);
	assign_index(&a);
	res = read_instructions(&a, &b);
	if (res == 0)
	{
		write(2, "Error\n", 6);
		free_stack(&a);
		free_stack(&b);
		return (1);
	}
	if (is_sorted(&a) && b.size == 0)
		write(1, "OK\n", 3);
	else
		write(1, "KO\n", 3);
	free_stack(&a);
	free_stack(&b);
	return (0);
}
