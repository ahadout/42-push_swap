/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahadout <mahadout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 23:47:09 by mahadout          #+#    #+#             */
/*   Updated: 2026/12/12 18:51:40 by mahadout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header/push_swap.h"

void	init_ps(t_ps *ps)
{
	int	i;

	ps->a.data = NULL;
	ps->a.head = 0;
	ps->a.size = 0;
	ps->a.cap = 0;
	ps->b.data = NULL;
	ps->b.head = 0;
	ps->b.size = 0;
	ps->b.cap = 0;
	ps->mode = MODE_NONE;
	ps->is_adaptive = 0;
	ps->is_bench = 0;
	ps->ops_count = 0;
	ps->disorder = 0;
	i = 0;
	while (i < OP_COUNT)
		ps->op_counts[i++] = 0;
}

int	allocate_stack(t_ps *ps, size_t input_count)
{
	ps->a.data = malloc(sizeof(int) * input_count);
	if (!(ps->a.data))
		return (-1);
	ps->b.data = malloc(sizeof(int) * input_count);
	if (!(ps->b.data))
	{
		free(ps->a.data);
		ps->a.data = NULL;
		return (-1);
	}
	ps->a.cap = input_count;
	ps->b.cap = input_count;
	return (0);
}

void	free_stack(t_ps *ps)
{
	if (!ps)
		return ;
	free(ps->a.data);
	free(ps->b.data);
	free(ps);
}

int	push_number(char **new_list, int new_ac, t_ps *ps)
{
	long	result;
	int		i;

	result = 0;
	i = new_ac - 1;
	while (i >= 0)
	{
		if (!ft_isflag(new_list[i]))
		{
			result = ft_atoi(new_list[i]);
			if (check_overflow(result) < 0)
				return (-1);
			stack_push((int)result, &ps->a);
		}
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
