/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rank.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahadout <mahadout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 00:52:42 by mahadout          #+#    #+#             */
/*   Updated: 2026/12/12 18:42:03 by mahadout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header/push_swap.h"

int	rank_of(t_stack *s, int i)
{
	int	j;
	int	rank;

	j = 0;
	rank = 0;
	while (j < s->size)
	{
		if (stack_get(s, i) > stack_get(s, j))
			rank++;
		j++;
	}
	return (rank);
}

int	rank_stack(t_stack *s)
{
	int	i;
	int	*ranks;

	ranks = malloc(sizeof(int) * s->size);
	if (!ranks)
		return (-1);
	i = 0;
	while (i < s->size)
	{
		ranks[i] = rank_of(s, i);
		i++;
	}
	i = 0;
	while (i < s->size)
	{
		s->data[(s->head + i) % s->cap] = ranks[i];
		i++;
	}
	free(ranks);
	return (0);
}
