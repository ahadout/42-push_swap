/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahadout <mahadout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 23:36:29 by mahadout          #+#    #+#             */
/*   Updated: 2026/12/12 00:51:53 by mahadout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header/push_swap.h"

int	ft_strlen(const char *str)
{
	int i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

void ft_putstr_fd(const char *str, int fd)
{
	write(fd, str, ft_strlen(str));
}

char *op_name(t_op op)
{
	char *opetations[OP_COUNT] = {"sa", "sb", "ss", "pa", "pb", "ra", "rb", "rr", "rra", "rrb", "rrr"};
	
	if (op >= OP_COUNT)
		return "";

	return opetations[op];
}

int	ft_isspace(char str)
{
	return(str == ' ' || (str >= 9 && str <= 13));
}

int	word_count(char *str)
{
	int found;
	int count;
	int i;

	found = 0;
	count = 0;
	i = 0;
	while (str[i])
	{
		if(ft_isspace(str[i]))
			found = 0;
		else if (found == 0)
		{
			found = 1;
			count++;
		}
		i++;
	}
	return (count);
}

int	inputs_count(int ac, char **av)
{
	int count;
	int i;

	count = 0;
	i = 1;
	while (i < ac)
	{
		count += word_count(av[i]);
		i++;
	}
	return (count);
}

int word_len(char *str)
{
	int len;

	len = 0;
	while(str[len] && !ft_isspace(str[len]))
		len++;
	return (len);
}

char *ft_strndup(char *str, int n)
{
	char *dup;
	int i;

	dup = malloc(n + 1);
	if (!dup)
		return (NULL);
	i = 0;
	while (i < n)
	{
		dup[i] = str[i];
		i++;
	}
	dup[i] = '\0';
	return (dup);
}
