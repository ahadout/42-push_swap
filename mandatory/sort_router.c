/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_router.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahadout <mahadout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 00:03:23 by mahadout          #+#    #+#             */
/*   Updated: 2026/12/12 18:49:15 by mahadout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header/push_swap.h"

int	sort_adaptive(t_ps *ps)
{
	ps->is_adaptive = 1;
	if (ps->disorder < 0.2)
	{
		ps->mode = MODE_SIMPLE;
		if (sort_simple(ps) < 0)
			return (-1);
	}
	else if (ps->disorder < 0.5)
	{
		ps->mode = MODE_MEDIUM;
		if (sort_medium(ps) < 0)
			return (-1);
	}
	else if (ps->disorder >= 0.5)
	{
		ps->mode = MODE_COMPLEX;
		if (sort_complex(ps) < 0)
			return (-1);
	}
	return (0);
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

static int	run_strategy(t_ps *ps)
{
	if (ps->a.size <= 5 && ps->mode == MODE_NONE)
	{
		manual_ops(ps);
		return (0);
	}
	if (ps->mode == MODE_SIMPLE)
		return (sort_simple(ps));
	if (ps->mode == MODE_MEDIUM)
		return (sort_medium(ps));
	if (ps->mode == MODE_COMPLEX)
		return (sort_complex(ps));
	return (sort_adaptive(ps));
}

int	sort_router(t_ps *ps)
{
	ps->disorder = compute_disorder(&ps->a);
	if (ps->disorder != 0 && run_strategy(ps) < 0)
		return (-1);
	if (ps->is_bench == 1)
		print_bench(ps);
	return (0);
}
