/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_inputs.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahadout <mahadout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 23:39:18 by mahadout          #+#    #+#             */
/*   Updated: 2026/12/18 22:03:00 by mahadout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header/push_swap.h"

void	free_arr(char **arr, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

int	add_words(char *arg, char **list, int *k)
{
	int	j;
	int	len;

	j = 0;
	while (arg[j])
	{
		if (ft_isspace(arg[j]))
			j++;
		else
		{
			len = word_len(arg + j);
			list[*k] = ft_strndup(arg + j, len);
			if (!list[*k])
				return (-1);
			(*k)++;
			j += len;
		}
	}
	return (0);
}

char	**get_inputs(int ac, char **av, int *new_ac)
{
	char	**list;
	int		i;
	int		k;

	list = malloc(sizeof(char *) * (inputs_count(ac, av) + 1));
	if (!list)
		return (NULL);
	i = 1;
	k = 0;
	while (i < ac)
	{
		if (add_words(av[i], list, &k) < 0)
		{
			free_arr(list, k);
			return (NULL);
		}
		i++;
	}
	list[k] = NULL;
	*new_ac = k;
	return (list);
}
