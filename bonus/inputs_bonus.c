/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   inputs_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahadout <mahadout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 16:00:35 by mahadout          #+#    #+#             */
/*   Updated: 2026/12/12 17:48:27 by mahadout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header/push_swap_checker.h"
#include "header/get_next_line.h"

int	inputs_checker(char **inputs_list)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (inputs_list[i])
	{
		if (validate_num(inputs_list[i]) < 0)
			return (-1);
		else
			count++;
		i++;
	}
	return (count);
}

int	push_number(char **new_list, int new_ac, t_ps *ps)
{
	long	result;
	int		i;

	result = 0;
	i = new_ac - 1;
	while (i >= 0)
	{
		result = ft_atoi(new_list[i]);
		if (check_overflow(result) < 0)
			return (-1);
		stack_push((int)result, &ps->a);
		i--;
	}
	return (0);
}

int	check_double(t_ps *ps)
{
	int	i;
	int	j;

	i = 0;
	while (i < ps->a.size)
	{
		j = i + 1;
		while (j < ps->a.size)
		{
			if (ps->a.data[i] == ps->a.data[j])
				return (-1);
			j++;
		}
		i++;
	}
	return (0);
}
