/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flags.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahadout <mahadout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 23:43:15 by mahadout          #+#    #+#             */
/*   Updated: 2026/12/12 18:27:25 by mahadout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header/push_swap.h"

int	ft_strcmp(char *s1, char *s2)
{
	while (*s1 && *s2 && (*s1 == *s2))
	{
		s1++;
		s2++;
	}
	return (*s1 - *s2);
}

int	ft_isflag(char *str)
{
	return (str[0] == '-' && str[1] == '-');
}

int	validate_flag(char *str, t_ps *ps)
{
	if (ft_strcmp(str, "--simple") == 0)
		return (ps->mode = MODE_SIMPLE, ps->is_adaptive = 0, 0);
	else if (ft_strcmp(str, "--medium") == 0)
		return (ps->mode = MODE_MEDIUM, ps->is_adaptive = 0, 0);
	else if (ft_strcmp(str, "--complex") == 0)
		return (ps->mode = MODE_COMPLEX, ps->is_adaptive = 0, 0);
	else if (ft_strcmp(str, "--adaptive") == 0)
		return (ps->is_adaptive = 1, ps->mode = MODE_NONE, 0);
	else if (ft_strcmp(str, "--bench") == 0)
		return (ps->is_bench = 1, 0);
	return (-1);
}

int	inputs_checker(char **inputs_list, t_ps *ps)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (inputs_list[i])
	{
		if (!ft_isflag(inputs_list[i]))
		{
			if (validate_num(inputs_list[i]) < 0)
				return (-1);
			else
				count++;
		}
		else if (validate_flag(inputs_list[i], ps) < 0)
		{
			return (-1);
		}
		i++;
	}
	return (count);
}
