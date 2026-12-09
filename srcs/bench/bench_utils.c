/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dsaib <dsaib@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 19:21:30 by dsaib             #+#    #+#             */
/*   Updated: 2026/12/09 19:22:45 by dsaib            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ft_putchar_fd(char c, int fd)
{
	write(fd, &c, 1);
}

void	ft_putstr_fd(char *s, int fd)
{
	if (!s)
		return ;
	while (*s)
	{
		ft_putchar_fd(*s, fd);
		s++;
	}
}

void	ft_putnbr_fd(int n, int fd)
{
	if (n == -2147483648)
	{
		ft_putstr_fd("-2147483648", fd);
		return ;
	}
	else if (n < 0)
	{
		ft_putchar_fd('-', fd);
		n = -n;
	}
	if (n >= 10)
		ft_putnbr_fd(n / 10, fd);
	ft_putchar_fd((n % 10) + '0', fd);
}

void	print_disorder(t_config *cfg)
{
	double	pct;
	int		whole;
	int		frac;

	if (!cfg)
		return ;
	pct = cfg->disorder * 100.0;
	whole = (int) pct;
	frac = (int)(((pct - whole) * 100.0) + 0.5);
	if (frac == 100)
	{
		whole += 1;
		frac = 0;
	}
	ft_putstr_fd("[bench]  disorder: ", 2);
	ft_putnbr_fd(whole, 2);
	ft_putchar_fd('.', 2);
	if (frac < 10)
		ft_putchar_fd('0', 2);
	ft_putnbr_fd(frac, 2);
	ft_putchar_fd('%', 2);
	ft_putchar_fd('\n', 2);
}

void	print_strategy(t_config *cfg)
{
	if (!cfg)
		return ;
	ft_putstr_fd("[bench]  strategy: ", 2);
	if (cfg->strategy == 1)
		ft_putstr_fd("Simple / O(n^2)\n", 2);
	else if (cfg->strategy == 2)
		ft_putstr_fd("Medium / O(n sqrt(n))\n", 2);
	else if (cfg->strategy == 3)
		ft_putstr_fd("Complex / O(n log n)\n", 2);
	else
	{
		if (cfg->disorder < 0.2)
			ft_putstr_fd("Adaptive / O(n^2)\n", 2);
		else if (cfg->disorder < 0.5)
			ft_putstr_fd("Adaptive / O(n sqrt(n))\n", 2);
		else
			ft_putstr_fd("Adaptive / O(n log(n))\n", 2);
	}
	ft_putstr_fd("[bench]  total_ops: ", 2);
	ft_putnbr_fd(cfg->total, 2);
	ft_putchar_fd('\n', 2);
}
