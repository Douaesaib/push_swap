/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dsaib <dsaib@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 19:52:11 by dsaib             #+#    #+#             */
/*   Updated: 2026/12/09 19:53:11 by dsaib            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "get_next_line.h"

static int	exec_swap_push(t_stack *a, t_stack *b, char *line)
{
	if (ft_strcmp(line, "sa\n") == 0)
		swap(a);
	else if (ft_strcmp(line, "sb\n") == 0)
		swap(b);
	else if (ft_strcmp(line, "ss\n") == 0)
	{
		swap(a);
		swap(b);
	}
	else if (ft_strcmp(line, "pa\n") == 0)
		push(b, a);
	else if (ft_strcmp(line, "pb\n") == 0)
		push(a, b);
	else
		return (0);
	return (1);
}

static int	exec_rotate(t_stack *a, t_stack *b, char *line)
{
	if (ft_strcmp(line, "ra\n") == 0)
		rotate(a);
	else if (ft_strcmp(line, "rb\n") == 0)
		rotate(b);
	else if (ft_strcmp(line, "rr\n") == 0)
	{
		rotate(a);
		rotate(b);
	}
	else if (ft_strcmp(line, "rra\n") == 0)
		rev_rotate(a);
	else if (ft_strcmp(line, "rrb\n") == 0)
		rev_rotate(b);
	else if (ft_strcmp(line, "rrr\n") == 0)
	{
		rev_rotate(a);
		rev_rotate(b);
	}
	else
		return (0);
	return (1);
}

int	exec_instructions(t_stack *a, t_stack *b, char *line)
{
	if (!a || !b || !line)
		return (0);
	if (exec_rotate(a, b, line) || exec_swap_push(a, b, line))
		return (1);
	else
		return (0);
}

int	read_instructions(t_stack *a, t_stack *b)
{
	char	*line;

	line = get_next_line(0);
	while (line)
	{
		if (exec_instructions(a, b, line) == 0)
		{
			free(line);
			return (0);
		}
		free(line);
		line = get_next_line(0);
	}
	return (1);
}
