/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dsaib <dsaib@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 19:20:51 by dsaib             #+#    #+#             */
/*   Updated: 2026/12/09 19:21:20 by dsaib            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	print_ops_a(t_config *cfg)
{
	ft_putstr_fd("[bench]  sa: ", 2);
	ft_putnbr_fd(cfg->sa, 2);
	ft_putstr_fd(" sb: ", 2);
	ft_putnbr_fd(cfg->sb, 2);
	ft_putstr_fd(" ss: ", 2);
	ft_putnbr_fd(cfg->ss, 2);
	ft_putstr_fd(" pa: ", 2);
	ft_putnbr_fd(cfg->pa, 2);
	ft_putstr_fd(" pb: ", 2);
	ft_putnbr_fd(cfg->pb, 2);
	ft_putchar_fd('\n', 2);
}

static void	print_ops_b(t_config *cfg)
{
	ft_putstr_fd("[bench]  ra: ", 2);
	ft_putnbr_fd(cfg->ra, 2);
	ft_putstr_fd(" rb: ", 2);
	ft_putnbr_fd(cfg->rb, 2);
	ft_putstr_fd(" rr: ", 2);
	ft_putnbr_fd(cfg->rr, 2);
	ft_putstr_fd(" rra: ", 2);
	ft_putnbr_fd(cfg->rra, 2);
	ft_putstr_fd(" rrb: ", 2);
	ft_putnbr_fd(cfg->rrb, 2);
	ft_putstr_fd(" rrr: ", 2);
	ft_putnbr_fd(cfg->rrr, 2);
	ft_putchar_fd('\n', 2);
}

void	print_bench(t_config *cfg)
{
	if (!cfg || !cfg->bench)
		return ;
	print_disorder(cfg);
	print_strategy(cfg);
	print_ops_a(cfg);
	print_ops_b(cfg);
}
