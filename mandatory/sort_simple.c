/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahadout <mahadout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 00:20:33 by mahadout          #+#    #+#             */
/*   Updated: 2026/12/12 18:50:10 by mahadout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header/push_swap.h"

int	find_min_index(t_stack *s)
{
	int	i;
	int	min_index;

	i = 1;
	min_index = 0;
	while (i < s->size)
	{
		if (stack_get(s, i) < stack_get(s, min_index))
			min_index = i;
		i++;
	}
	return (min_index);
}

void	bring_min_to_top(t_ps *ps)
{
	int	min_index;
	int	i;

	min_index = find_min_index(&ps->a);
	i = 0;
	while (i < min_index)
	{
		op(ps, OP_RA);
		i++;
	}
}

int	sort_simple(t_ps *ps)
{
	if (rank_stack(&ps->a) < 0)
		return (-1);
	while (ps->a.size > 0)
	{
		bring_min_to_top(ps);
		op(ps, OP_PB);
	}
	while (ps->b.size > 0)
		op(ps, OP_PA);
	return (0);
}
