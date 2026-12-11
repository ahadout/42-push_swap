/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahadout <mahadout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 00:23:52 by mahadout          #+#    #+#             */
/*   Updated: 2026/12/12 00:25:38 by mahadout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header/push_swap.h"

int ft_sqrt(int n)
{
	int i;

	if (n <= 0)
		return (0);
	i = 1;
	while (i * i <= n)
		i++;
	return (i - 1);
}

int get_max_index(t_stack *s, int range_size)
{
	int i;
	int max_index;

	i = 1;
	max_index = 0;

	while (i < range_size)
	{
		if (stack_get(s, i) > stack_get(s, max_index))
			max_index = i;
		i++;
	}

	return max_index;
}

void bring_max_to_top(t_ps *ps, int range_size)
{
	int i;
	int max_index;

	max_index = get_max_index(&ps->b, range_size);
	i = 0;

	while (i < max_index)
	{
		op(ps, OP_RB);
		i++;
	}
	op(ps, OP_PA);
	i = 0;
	while (i < max_index)
	{
		op(ps, OP_RRB);
		i++;
	}
}

void restore_stack_a(t_ps *ps, int range, int n)
{
	int remaining;


	remaining = n % range;
	if (remaining == 0)
		remaining = range;

	while (ps->b.size > 0)
	{
		bring_max_to_top(ps, remaining);
		remaining--;
		if (remaining == 0)
			remaining = range;
	}
}