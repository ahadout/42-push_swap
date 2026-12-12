/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahadout <mahadout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 23:56:09 by mahadout          #+#    #+#             */
/*   Updated: 2026/12/12 18:28:03 by mahadout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header/push_swap.h"

void	op_swaps(t_ps *ps, t_op op)
{
	if (op == OP_SA || op == OP_SS)
		swap_stack(&ps->a);
	if (op == OP_SB || op == OP_SS)
		swap_stack(&ps->b);
}

void	op_pushes(t_ps *ps, int op)
{
	if (op == OP_PA)
		stack_push(pop_stack(&ps->b), &ps->a);
	if (op == OP_PB)
		stack_push(pop_stack(&ps->a), &ps->b);
}

void	op_rotations(t_ps *ps, t_op op)
{
	if (op == OP_RA || op == OP_RR)
		rotate_stack(&ps->a);
	if (op == OP_RB || op == OP_RR)
		rotate_stack(&ps->b);
}

void	op_rrotations(t_ps *ps, t_op op)
{
	if (op == OP_RRA || op == OP_RRR)
		r_rotate_stack(&ps->a);
	if (op == OP_RRB || op == OP_RRR)
		r_rotate_stack(&ps->b);
}

void	op(t_ps *ps, t_op op)
{
	op_pushes(ps, op);
	op_swaps(ps, op);
	op_rotations(ps, op);
	op_rrotations(ps, op);
	ps->ops_count++;
	ps->op_counts[op]++;
	ft_putstr_fd((char *)op_name(op), 1);
	ft_putstr_fd("\n", 1);
}
