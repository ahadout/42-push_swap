/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahadout <mahadout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 00:05:29 by mahadout          #+#    #+#             */
/*   Updated: 2026/12/17 23:45:38 by mahadout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header/push_swap.h"

static const char	*mode_name(int mode)
{
	if (mode == MODE_MEDIUM)
		return ("Medium");
	if (mode == MODE_COMPLEX)
		return ("Complex");
	return ("Simple");
}

static const char	*mode_complexity(int mode)
{
	if (mode == MODE_MEDIUM)
		return ("O(n sqrt(n))");
	if (mode == MODE_COMPLEX)
		return ("O(n log n)");
	return ("O(n^2)");
}

static void	print_strategy(t_ps *ps)
{
	ft_putstr_fd("[bench] strategy: ", 2);
	if (ps->is_adaptive == 1)
		ft_putstr_fd("Adaptive", 2);
	else
		ft_putstr_fd(mode_name(ps->mode), 2);
	ft_putstr_fd(" / ", 2);
	ft_putstr_fd(mode_complexity(ps->mode), 2);
	ft_putstr_fd("\n", 2);
}

static void	print_ops(t_ps *ps)
{
	int	i;

	ft_putstr_fd("[bench] ", 2);
	i = 0;
	while (i < OP_COUNT)
	{
		ft_putstr_fd(op_name(i), 2);
		ft_putstr_fd(": ", 2);
		ft_putnbr_fd(ps->op_counts[i], 2);
		ft_putstr_fd(" ", 2);
		i++;
	}
	ft_putstr_fd("\n", 2);
}

void	print_bench(t_ps *ps)
{
	print_disorder(ps->disorder);
	ft_putstr_fd("\n", 2);
	print_strategy(ps);
	ft_putstr_fd("[bench] total_ops: ", ps->ops_count);
	ft_putnbr_fd(ps->ops_count, 2);
	ft_putstr_fd("\n", 2);
	print_ops(ps);
}
