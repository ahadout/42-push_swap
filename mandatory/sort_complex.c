/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahadout <mahadout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 00:28:19 by mahadout          #+#    #+#             */
/*   Updated: 2026/12/12 18:42:47 by mahadout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header/push_swap.h"

int	get_max_bit(int n)
{
	int	max_bit;

	max_bit = 0;
	while (n > 0)
	{
		n /= 2;
		max_bit++;
	}
	return (max_bit);
}

static void	radix_pass(t_ps *ps, int bit, int size)
{
	int	j;

	j = 0;
	while (j < size)
	{
		if ((stack_get(&ps->a, 0) >> bit) & 1)
			op(ps, OP_RA);
		else
			op(ps, OP_PB);
		j++;
	}
	while (ps->b.size > 0)
		op(ps, OP_PA);
}

int	sort_complex(t_ps *ps)
{
	int	max_bit;
	int	bit;
	int	size;

	size = ps->a.size;
	if (rank_stack(&ps->a) < 0)
		return (-1);
	max_bit = get_max_bit(size - 1);
	bit = 0;
	while (bit < max_bit)
	{
		radix_pass(ps, bit, size);
		bit++;
	}
	return (0);
}
