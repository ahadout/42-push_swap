/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahadout <mahadout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 23:45:13 by mahadout          #+#    #+#             */
/*   Updated: 2026/12/12 18:53:12 by mahadout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header/push_swap.h"

void	stack_push(int value, t_stack *s)
{
	if (s->size >= s->cap)
		return ;
	s->head = (s->head - 1 + s->cap) % s->cap;
	s->data[s->head] = value;
	s->size++;
}

int	stack_get(t_stack *s, int index)
{
	return (s->data[(s->head + index) % s->cap]);
}

int	pop_stack(t_stack *s)
{
	int	value;

	if (s->size == 0)
		return (0);
	value = s->data[s->head];
	s->head = (s->head + 1) % s->cap;
	s->size--;
	return (value);
}
