/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dsaib <dsaib@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 19:16:03 by dsaib             #+#    #+#             */
/*   Updated: 2026/12/09 19:20:03 by dsaib            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_node	*new_node(int value)
{
	t_node	*node;

	node = malloc(sizeof(t_node));
	if (!node)
		return (NULL);
	node->value = value;
	node->index = -1;
	node->prev = NULL;
	node->next = NULL;
	return (node);
}

void	add_back(t_stack *stack, t_node *new)
{
	if (!stack || !new)
		return ;
	if (stack->size == 0 && stack->top == NULL)
	{
		stack->top = new;
		new->prev = NULL;
	}
	else
	{
		stack->bottom->next = new;
		new->prev = stack->bottom;
	}
	new->next = NULL;
	stack->size += 1;
	stack->bottom = new;
}

void	free_stack(t_stack *stack)
{
	t_node	*current;
	t_node	*next;

	if (!stack)
		return ;
	current = stack->top;
	while (current)
	{
		next = current->next;
		free(current);
		current = next;
	}
	stack->top = NULL;
	stack->bottom = NULL;
	stack->size = 0;
}

void	assign_index(t_stack *a)
{
	t_node	*curr;
	t_node	*comp;
	int		rank;

	if (!a || !a->top)
		return ;
	curr = a->top;
	while (curr)
	{
		rank = 0;
		comp = a->top;
		while (comp)
		{
			if (comp->value < curr->value)
				rank += 1;
			comp = comp->next;
		}
		curr->index = rank;
		curr = curr->next;
	}
}

int	ft_sqrt(int n)
{
	long	i;

	if (n <= 0)
		return (0);
	i = 1;
	while (i * i < n)
		i += 1;
	return ((int)i);
}
