/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_checker.h                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahadout <mahadout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 18:15:16 by mahadout          #+#    #+#             */
/*   Updated: 2026/12/12 18:21:15 by mahadout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_CHECKER_H
# define PUSH_SWAP_CHECKER_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>

typedef struct s_stack
{
	int	*data;
	int	head;
	int	size;
	int	cap;
}	t_stack;

typedef enum e_op
{
	OP_SA,
	OP_SB,
	OP_SS,
	OP_PA,
	OP_PB,
	OP_RA,
	OP_RB,
	OP_RR,
	OP_RRA,
	OP_RRB,
	OP_RRR,
	OP_COUNT
}	t_op;

typedef struct s_ps
{
	t_stack	a;
	t_stack	b;
	float	disorder;
}	t_ps;

int		ft_isspace(char str);
int		word_count(char *str);
int		inputs_count(int ac, char **av);
int		word_len(char *str);
char	*ft_strndup(char *str, int n);
void	free_arr(char **arr, int n);
char	**get_inputs(int ac, char **av, int *new_ac);
int		ft_isdigit(char c);
int		ft_issign(char c);
int		validate_num(char *str);
int		check_overflow(long result);
long	ft_atoi(char *str);
int		inputs_checker(char **inputs_list);
int		push_number(char **new_list, int new_ac, t_ps *ps);
int		check_double(t_ps *ps);
void	stack_push(int value, t_stack *s);
int		stack_get(t_stack *s, int index);
int		pop_stack(t_stack *s);
void	init_ps(t_ps *ps);
int		allocate_stack(t_ps *ps, size_t input_count);
void	free_stack(t_ps *ps);
void	swap_stack(t_stack *s);
void	rotate_stack(t_stack *s);
void	r_rotate_stack(t_stack *s);
void	op_swaps(t_ps *ps, t_op op);
void	op_pushes(t_ps *ps, int op);
void	op_rotations(t_ps *ps, t_op op);
void	op_rrotations(t_ps *ps, t_op op);
void	op(t_ps *ps, t_op op);
int		ft_strcmp(char *s1, char *s2);
int		get_op_from_move(t_ps *ps, char *move);
int		check_moves(t_ps *ps);
float	compute_disorder(t_stack *a);

#endif