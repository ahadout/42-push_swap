/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_init_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahadout <mahadout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 16:04:46 by mahadout          #+#    #+#             */
/*   Updated: 2026/12/12 18:12:35 by mahadout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header/push_swap_checker.h"
#include "header/get_next_line.h"

void	init_ps(t_ps *ps)
{
	ps->a.data = NULL;
	ps->a.head = 0;
	ps->a.size = 0;
	ps->a.cap = 0;
	ps->b.data = NULL;
	ps->b.head = 0;
	ps->b.size = 0;
	ps->b.cap = 0;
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
