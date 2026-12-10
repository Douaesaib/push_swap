/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dsaib <dsaib@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 19:32:00 by dsaib             #+#    #+#             */
/*   Updated: 2026/12/09 19:38:19 by dsaib            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <stdlib.h>
# include <stddef.h>

typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*prev;
	struct s_node	*next;
}	t_node;

typedef struct s_stack
{
	t_node	*top;
	t_node	*bottom;
	int		size;
}	t_stack;

typedef struct s_config
{
	int		strategy;
	int		bench;
	double	disorder;
	int		sa;
	int		sb;
	int		ss;
	int		pa;
	int		pb;
	int		ra;
	int		rb;
	int		rr;
	int		rra;
	int		rrb;
	int		rrr;
	int		total;
}	t_config;

int		ft_sqrt(int n);

void	assign_index(t_stack *a);

void	free_stack(t_stack *stack);

void	add_back(t_stack *stack, t_node *new);

t_node	*new_node(int value);

void	ra(t_stack *a, t_config *cfg);

void	rb(t_stack *b, t_config *cfg);

void	rr(t_stack *a, t_stack *b, t_config *cfg);

void	pb(t_stack *a, t_stack *b, t_config *cfg);

void	pa(t_stack *a, t_stack *b, t_config *cfg);

void	ss(t_stack *a, t_stack *b, t_config *cfg);

void	sb(t_stack *b, t_config *cfg);

void	sa(t_stack *a, t_config *cfg);

void	rra(t_stack *a, t_config *cfg);

void	rrb(t_stack *b, t_config *cfg);

void	rrr(t_stack *a, t_stack *b, t_config *cfg);

char	**ft_split(char const *s, char c);

int		is_duplicate(t_stack *a, int num);

long	ft_atol(char *str);

int		is_valid_num(char *str);

void	error_exit(char **tab, t_stack *a);

void	free_split(char **tab);

void	parse_args(int argc, char **argv, t_stack *a, t_config *cfg);

void	sort_medium(t_stack *a, t_stack *b, t_config *cfg);

void	sort_simple(t_stack *a, t_stack *b, t_config *cfg);

void	sort_adaptive(t_stack *a, t_stack *b, t_config *cfg);

int		is_sorted(t_stack *a);

void	ft_putchar_fd(char c, int fd);

void	ft_putstr_fd(char *s, int fd);

void	ft_putnbr_fd(int n, int fd);

void	print_disorder(t_config *cfg);

void	print_strategy(t_config *cfg);

void	print_bench(t_config *cfg);

double	compute_disorder(t_stack *a);

void	sort_complex(t_stack *a, t_stack *b, t_config *cfg);

int		push(t_stack *src, t_stack *dst);

int		rev_rotate(t_stack *stack);

int		rotate(t_stack *stack);

int		swap(t_stack *s);

int		read_instructions(t_stack *a, t_stack *b);

int		exec_instructions(t_stack *a, t_stack *b, char *line);

int		ft_strcmp(const char *s1, const char *s2);

#endif