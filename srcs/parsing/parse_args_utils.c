/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dsaib <dsaib@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 19:04:18 by dsaib             #+#    #+#             */
/*   Updated: 2026/12/09 19:12:41 by dsaib            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_valid_num(char *str)
{
	int	i;

	if (!str || !str[0])
		return (0);
	i = 0;
	if (str[i] == '+' || str[i] == '-')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

long	ft_atol(char *str)
{
	int		i;
	int		signe;
	long	res;

	i = 0;
	signe = 1;
	if (!str || !str[0])
		return (0);
	while (str[i] == ' ' || str[i] == '\t')
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			signe *= -1;
		i++;
	}
	res = 0;
	while (str[i] >= '0' && str[i] <= '9')
	{
		res = (res * 10) + (str[i] - '0');
		if (res > 2147483648)
			return (res * signe);
		i++;
	}
	return (res * signe);
}

int	is_duplicate(t_stack *a, int num)
{
	t_node	*curr;

	if (!a)
		return (0);
	curr = a->top;
	while (curr)
	{
		if (curr->value == num)
			return (1);
		curr = curr->next;
	}
	return (0);
}

void	free_split(char **tab)
{
	int	i;

	if (!tab)
		return ;
	i = 0;
	while (tab[i] != NULL)
	{
		free(tab[i]);
		i++;
	}
	free(tab);
}

void	error_exit(char **tab, t_stack *a)
{
	if (tab)
		free_split(tab);
	if (a)
		free_stack(a);
	write(2, "Error\n", 6);
	exit(1);
}
