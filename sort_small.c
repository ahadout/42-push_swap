/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahadout <mahadout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 00:00:20 by mahadout          #+#    #+#             */
/*   Updated: 2026/12/12 00:15:47 by mahadout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header/push_swap.h"

void sort_two(t_ps *ps)
{
	op(ps, OP_SA);
}

void	sort_three(t_ps *ps)
{
	int	a;
	int	b;
	int	c;

	a = stack_get(&ps->a, 0);
	b = stack_get(&ps->a, 1);
	c = stack_get(&ps->a, 2);
	if (a < b && b > c && a < c)
	{
		op(ps, OP_SA);
		op(ps, OP_RA);
	}
	else if (a > b && b < c && a < c)
		op(ps, OP_SA);
	else if (a < b && b > c && a > c)
		op(ps, OP_RRA);
	else if (a > b && b < c && a > c)
		op(ps, OP_RA);
	else if (a > b && b > c)
	{
		op(ps, OP_SA);
		op(ps, OP_RRA);
	}
}

void sort_four(t_ps *ps)
{
	bring_min_to_top(ps);
	op(ps, OP_PB);
	sort_three(ps);
	op(ps, OP_PA);
}

void sort_five(t_ps *ps)
{
	bring_min_to_top(ps);
	op(ps, OP_PB);
	bring_min_to_top(ps);
	op(ps, OP_PB);
	sort_three(ps);
	op(ps, OP_PA);
	op(ps, OP_PA);
}

void	manual_ops(t_ps *ps)
{
	if (ps->a.size == 2)
        sort_two(ps);
    else if (ps->a.size == 3)
        sort_three(ps);
    else if (ps->a.size == 4)
        sort_four(ps);
    else if (ps->a.size == 5)
        sort_five(ps);
}