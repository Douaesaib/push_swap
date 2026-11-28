#include "push_swap.h"
#include <stdio.h>
static int	ft_strcmp(const char *s1, const char *s2)
{
	size_t	i;

	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}
static void	ft_error(void)
{
	write(2, "Error\n", 6);
	exit(1);
}

static void	check_flag(char *arg, t_config *cfg, int *set)
{
	if (ft_strcmp(arg, "--bench") == 0)
	{
		if (cfg->bench)
			ft_error();
		cfg->bench = 1;
		return ;
	}
	if (*set)
		ft_error();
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
		ft_error();
}

int	parse_flags(int argc, char **argv, t_config *cfg)
{
	int	i;
	int	set;

	i = 1;
	set = 0;
	while (i < argc && argv[i][0] == '-' && argv[i][1] == '-')
	{
		check_flag(argv[i], cfg, &set);
		i++;
	}
	return (i);
}
