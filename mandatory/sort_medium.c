/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahadout <mahadout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 00:23:09 by mahadout          #+#    #+#             */
/*   Updated: 2026/12/12 18:45:01 by mahadout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header/push_swap.h"

void	push_range(t_ps *ps, int start, int end)
{
	int	remaining;
	int	rank;

	remaining = end - start;
	while (remaining > 0)
	{
		rank = stack_get(&ps->a, 0);
		if (rank >= start && rank < end)
		{
			op(ps, OP_PB);
			remaining--;
		}
		else
			op(ps, OP_RA);
	}
}

int	sort_medium(t_ps *ps)
{
	int	n;
	int	range;
	int	end;
	int	start;

	n = ps->a.size;
	range = ft_sqrt(n);
	if (rank_stack(&ps->a) < 0)
		return (-1);
	start = 0;
	while (start < n)
	{
		end = start + range;
		if (end > n)
			end = n;
		push_range(ps, start, end);
		start = end;
	}
	restore_stack_a(ps, range, n);
	return (0);
}
