/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahadout <mahadout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 19:04:18 by mahadout          #+#    #+#             */
/*   Updated: 2026/12/18 22:31:48 by mahadout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H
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

typedef enum e_mode
{
	MODE_NONE,
	MODE_SIMPLE,
	MODE_MEDIUM,
	MODE_COMPLEX
}	t_mode;

typedef struct s_ps
{
	t_stack	a;
	t_stack	b;
	int		mode;
	int		is_adaptive;
	int		is_bench;
	int		ops_count;
	int		op_counts[OP_COUNT];
	float	disorder;
}	t_ps;

int		ft_isspace(char str);
char	**get_inputs(int ac, char **av, int *new_ac);
int		word_count(char *str);
int		inputs_count(int ac, char **av);
int		word_len(char *str);
char	*ft_strndup(char *str, int n);
void	free_arr(char **arr, int n);
int		add_words(char *arg, char **list, int *k);
char	**get_inputs(int ac, char **av, int *new_ac);
int		ft_isdigit(char c);
int		ft_issign(char c);
int		validate_num(char *str);
int		check_overflow(long result);
long	ft_atoi(char *str);
int		ft_strcmp(char *s1, char *s2);
int		validate_flag(char *str, t_ps *ps);
int		inputs_checker(char **inputs_list, t_ps *ps);
void	stack_push(int value, t_stack *s);
int		stack_get(t_stack *s, int index);
int		pop_stack(t_stack *s);
void	init_ps(t_ps *ps);
int		allocate_stack(t_ps *ps, size_t input_count);
void	free_stack(t_ps *ps);
int		push_number(char **new_list, int new_ac, t_ps *ps);
int		check_double(t_ps *ps);
void	swap_stack(t_stack *s);
void	rotate_stack(t_stack *s);
void	r_rotate_stack(t_stack *s);
void	op_swaps(t_ps *ps, t_op op);
void	op_pushes(t_ps *ps, int op);
void	op_rotations(t_ps *ps, t_op op);
void	op_rrotations(t_ps *ps, t_op op);
void	op(t_ps *ps, t_op op);
void	sort_two(t_ps *ps);
void	sort_three(t_ps *ps);
void	sort_four(t_ps *ps);
void	sort_five(t_ps *ps);
int		sort_adaptive(t_ps *ps);
int		sort_router(t_ps *ps);
void	ft_putnbr_fd(int n, int fd);
void	print_disorder(float disorder);
void	print_bench(t_ps *ps);
int		find_min_index(t_stack *s);
void	bring_min_to_top(t_ps *ps);
int		sort_simple(t_ps *ps);
int		ft_sqrt(int n);
int		get_max_index(t_stack *s, int range_size);
void	bring_max_to_top(t_ps *ps, int range_size);
void	restore_stack_a(t_ps *ps, int range, int n);
void	push_range(t_ps *ps, int start, int end);
int		sort_medium(t_ps *ps);
int		get_max_bit(int n);
int		sort_complex(t_ps *ps);
char	*op_name(t_op op);
int		ft_strlen(const char *str);
void	ft_putstr_fd(const char *str, int fd);
int		rank_of(t_stack *s, int i);
int		rank_stack(t_stack *s);
float	compute_disorder(t_stack *a);
int		ft_isflag(char *str);

#endif