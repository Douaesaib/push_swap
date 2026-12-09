/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dsaib <dsaib@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 19:15:08 by dsaib             #+#    #+#             */
/*   Updated: 2026/12/09 19:15:09 by dsaib            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_strcmp(const char *s1, const char *s2)
{
	size_t	i;

	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

static int	check_flag(char *arg, t_config *cfg, int *set)
{
	if (ft_strcmp(arg, "--bench") == 0)
	{
		if (cfg->bench)
			return (0);
		cfg->bench = 1;
		return (1);
	}
	if (*set)
		return (0);
	*set = 1;
	if (ft_strcmp(arg, "--simple") == 0)
		cfg->strategy = 1;
	else if (ft_strcmp(arg, "--medium") == 0)
		cfg->strategy = 2;
	else if (ft_strcmp(arg, "--complex") == 0)
		cfg->strategy = 3;
	else if (ft_strcmp(arg, "--adaptive") == 0)
		cfg->strategy = 0;
	else
		return (0);
	return (1);
}

static void	add_number(char *str, char **split, t_stack *a)
{
	long	num;
	t_node	*node;

	if (is_valid_num(str) == 0)
		error_exit(split, a);
	num = ft_atol(str);
	if (num < -2147483648 || num > 2147483647 || is_duplicate(a, num))
		error_exit(split, a);
	node = new_node(num);
	if (!node)
		error_exit(split, a);
	add_back(a, node);
}

static void	parse_tokens(char **split, t_stack *a, t_config *cfg, int *set)
{
	int	j;

	j = 0;
	while (split[j])
	{
		if (split[j][0] == '-' && split[j][1] == '-')
		{
			if (!check_flag(split[j], cfg, set))
				error_exit(split, a);
		}
		else
			add_number(split[j], split, a);
		j++;
	}
}

void	parse_args(int argc, char **argv, t_stack *a, t_config *cfg)
{
	int		i;
	int		set;
	char	**split;

	i = 1;
	set = 0;
	while (i < argc)
	{
		split = ft_split(argv[i], ' ');
		if (!split || !split[0])
			error_exit(split, a);
		parse_tokens(split, a, cfg, &set);
		free_split(split);
		i++;
	}
}
