/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moves_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahadout <mahadout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 16:09:52 by mahadout          #+#    #+#             */
/*   Updated: 2026/12/12 17:50:34 by mahadout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header/push_swap_checker.h"
#include "header/get_next_line.h"

int	ft_strcmp(char *s1, char *s2)
{
	while (*s1 && *s2 && (*s1 == *s2))
	{
		s1++;
		s2++;
	}
	return (*s1 - *s2);
}

float	compute_disorder(t_stack *a)
{
	float	mistakes;
	float	total_pairs;
	int		i;
	int		j;

	mistakes = 0;
	total_pairs = 0;
	i = 0;
	while (i < a->size)
	{
		j = i + 1;
		while (j < a->size)
		{
			total_pairs++;
			if (stack_get(a, i) > stack_get(a, j))
				mistakes++;
			j++;
		}
		i++;
	}
	if (total_pairs == 0)
		return (0);
	return (mistakes / total_pairs);
}

int	get_op_from_move(t_ps *ps, char *move)
{
	if (ft_strcmp(move, "sa\n") == 0)
		return (op(ps, OP_SA), 0);
	else if (ft_strcmp(move, "sb\n") == 0)
		return (op(ps, OP_SB), 0);
	else if (ft_strcmp(move, "ss\n") == 0)
		return (op(ps, OP_SS), 0);
	else if (ft_strcmp(move, "pa\n") == 0)
		return (op(ps, OP_PA), 0);
	else if (ft_strcmp(move, "pb\n") == 0)
		return (op(ps, OP_PB), 0);
	else if (ft_strcmp(move, "ra\n") == 0)
		return (op(ps, OP_RA), 0);
	else if (ft_strcmp(move, "rb\n") == 0)
		return (op(ps, OP_RB), 0);
	else if (ft_strcmp(move, "rr\n") == 0)
		return (op(ps, OP_RR), 0);
	else if (ft_strcmp(move, "rra\n") == 0)
		return (op(ps, OP_RRA), 0);
	else if (ft_strcmp(move, "rrb\n") == 0)
		return (op(ps, OP_RRB), 0);
	else if (ft_strcmp(move, "rrr\n") == 0)
		return (op(ps, OP_RRR), 0);
	else
		return (-1);
}

int	check_moves(t_ps *ps)
{
	char	*move;
	int		error;

	error = 0;
	move = get_next_line(0);
	while (move)
	{
		if (!error && get_op_from_move(ps, move) < 0)
			error = 1;
		free(move);
		move = get_next_line(0);
	}
	if (error)
		return (-2);
	if (ps->b.size != 0)
		return (-1);
	if (compute_disorder(&ps->a) != 0)
		return (-1);
	return (0);
}
