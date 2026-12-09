/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dsaib <dsaib@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 19:03:56 by dsaib             #+#    #+#             */
/*   Updated: 2026/12/09 19:04:06 by dsaib            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	size;
	char	*str;
	size_t	i;

	if (!s)
		return (NULL);
	size = 0;
	while (s[size])
		size++;
	if (start >= size)
		len = 0;
	else if (len > size - start)
		len = size - start;
	str = malloc(len + 1);
	if (!str)
		return (NULL);
	i = 0;
	while (i < len)
	{
		str[i] = s[start + i];
		i++;
	}
	str[i] = '\0';
	return (str);
}

static size_t	count_word(char const *str, char c)
{
	int		i;
	int		start;
	size_t	count;

	i = 0;
	start = 0;
	count = 0;
	while (str[i] != '\0')
	{
		if (str[i] == c || (str[i] >= 9 && str[i] <= 13))
			start = 0;
		if (!(str[i] == c || (str[i] >= 9 && str[i] <= 13)) && start == 0)
		{
			count++;
			start = 1;
		}
		i++;
	}
	return (count);
}

static char	**freee(char **tab, int j)
{
	while (j > 0)
	{
		j--;
		free(tab[j]);
	}
	free(tab);
	return (NULL);
}

static char	**remp_tab(char **tab, const char *s, char c)
{
	int	i;
	int	j;
	int	start;

	i = 0;
	j = 0;
	start = 0;
	while (s[i] != '\0')
	{
		while (s[i] == c || (s[i] >= 9 && s[i] <= 13))
			i++;
		if (s[i] == '\0')
			break ;
		start = i;
		while (!(s[i] == c || (s[i] >= 9 && s[i] <= 13)) && s[i] != '\0')
			i++;
		tab[j] = ft_substr(s, start, (i - start));
		if (!tab[j])
			return (freee(tab, j));
		j++;
	}
	tab[j] = NULL;
	return (tab);
}

char	**ft_split(char const *s, char c)
{
	char	**tab;
	size_t	words;

	if (!s)
		return (NULL);
	words = count_word(s, c);
	tab = malloc((words + 1) * sizeof(char *));
	if (!tab)
		return (NULL);
	return (remp_tab(tab, s, c));
}
