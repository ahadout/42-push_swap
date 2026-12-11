/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahadout <mahadout@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 23:05:17 by mahadout          #+#    #+#             */
/*   Updated: 2026/12/11 23:05:31 by mahadout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header/push_swap.h"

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

int word_len(char *str)
{
	int len;

	len = 0;
	while(str[len] && !ft_isspace(str[len]))
		len++;
	return (len);
}

void free_arr(char **arr, int n)
{
	int i;

	i = 0;
	while (i < n)
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

char **get_inputs(int ac, char **av, int *new_ac)
{
	char **inputs_list;
	size_t count_inputs;
	int i;
	int j;
	int k;

	i = 1;
	k = 0;
	count_inputs = inputs_count(ac, av);
	inputs_list = malloc(sizeof(char *) * (count_inputs + 1));
	if (!inputs_list)
		return (NULL);
	while (i < ac)
	{
		j = 0;
		while (av[i][j])
		{
			if (!ft_isspace(av[i][j]))
			{
				inputs_list[k] = ft_strndup(av[i] + j, word_len(av[i] + j));
				if (!inputs_list[k])
				{
					free_arr(inputs_list, k);
					return (NULL);
				}
				k++;
				j += word_len(av[i] + j);
			}
			else
			{
				j++;
			}
		}
		i++;
	}
	inputs_list[k] = NULL;
	*new_ac = k;
	return (inputs_list);
}

int ft_isflag(char *str)
{
	return(str[0] == '-' && str[1] == '-');
}

int ft_isdigit(char c)
{
	return (c >= '0' && c <= '9');
}
int ft_issign(char c)
{
	return (c == '-' || c == '+');
}
int validate_num(char *str)
{
	int i;

	i = 0;
	if (ft_issign(str[i]))
		i++;
	if (str[i] == '\0')
		return (-1);
	while (str[i] && ft_isdigit(str[i]))
		i++;
	if (str[i] != '\0')
		return (-1);
	return 0;
}

int ft_strcmp(char *s1, char *s2)
{
	while (*s1 && *s2 && (*s1 == *s2))
	{
		s1++;
		s2++;
	}

	return (*s1 - *s2);
}

int validate_flag(char *str, t_ps *ps)
{
	if (ft_strcmp(str, "--simple") == 0)
		return (ps->mode = MODE_SIMPLE, ps->is_adaptive = 0, 0);
	else if (ft_strcmp(str, "--medium") == 0)
		return (ps->mode = MODE_MEDIUM,ps->is_adaptive = 0, 0);
	else if (ft_strcmp(str, "--complex") == 0)
		return (ps->mode= MODE_COMPLEX,ps->is_adaptive = 0 ,0);
	else if (ft_strcmp(str, "--adaptive") == 0)
		return (ps->is_adaptive = 1, ps->mode = MODE_NONE, 0);
	else if (ft_strcmp(str, "--bench") == 0)
		return (ps->is_bench = 1, 0);

	return (-1);
}

int inputs_checker(char **inputs_list, t_ps *ps)
{
	int i;
	int  count;

	i = 0;
	count = 0;
	while(inputs_list[i])
	{
		if (!ft_isflag(inputs_list[i]))
		{
			if (validate_num(inputs_list[i]) < 0)
				return (-1);
			else
				count++;
		} else if (validate_flag(inputs_list[i], ps) < 0) {
			return (-1);
		}
		i++;
	}
	return count;
}


int  check_overflow(long result)
{
	if (result > (long)INT_MAX || result < (long)INT_MIN)
		return -1;
	return 0;
}

long ft_atoi(char *str)
{
	int sign;
	long result;
	int i;

	i = 0;
	result = 0;
	sign = 1;
	if (ft_issign(str[i]))
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i] && ft_isdigit(str[i]))
	{
		result = result * 10 + (str[i] - '0');
		if (result > (long)INT_MAX + 1)
			return (result * sign);
		i++;
	}
	return (result * sign);
}

void stack_push(int value, t_stack *s)
{
	if (s->size >= s->cap)
		return;
	s->head  = (s->head - 1 + s->cap) % s->cap;
	s->data[s->head] = value;
	s->size++;
}

int stack_get(t_stack *s, int index)
{
	return (s->data[(s->head + index) % s->cap]);
}

void free_stack(t_ps *ps)
{
	if (!ps)
		return ;
	free(ps->a.data);
	free(ps->b.data);
	free(ps);
}

int push_number(char **new_list, int new_ac, t_ps *ps)
{
	long result;
	int i;

	result = 0;
	i = new_ac - 1;
	while (i >= 0)
	{
		if (!ft_isflag(new_list[i]))
		{
			result = ft_atoi(new_list[i]);
			if (check_overflow(result) < 0)
				return (-1);
			stack_push((int)result, &ps->a);
		}
		i--;
	}
	return (0);
}


void init_ps(t_ps *ps)
{
	int i;

	ps->a.data = NULL;
	ps->a.head = 0;
	ps->a.size = 0;
	ps->a.cap = 0;
	ps->b.data = NULL;
	ps->b.head = 0;
	ps->b.size = 0;
	ps->b.cap = 0;
	ps->mode = MODE_NONE;
	ps->is_adaptive = 0;
	ps->is_bench = 0;
	ps->ops_count = 0;
	ps->disorder = 0;

	i = 0;
	while (i < OP_COUNT)
		ps->op_counts[i++] = 0;
}

int allocate_stack(t_ps *ps, size_t input_count)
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
	return 0;
}

void swap_stack(t_stack *s)
{
	int tmp = s->data[s->head];
	s->data[s->head] = s->data[(s->head + 1) % s->cap];
	s->data[(s->head + 1) % s->cap] = tmp;
}

void rotate_stack(t_stack *s)
{
	int v;

	v = stack_get(s, 0);
	s->head = (s->head + 1) % s->cap;
	s->data[(s->head + s->size - 1) % s->cap] = v;
}

void r_rotate_stack(t_stack *s)
{
	int v;

	v = stack_get(s, s->size - 1);
	s->head = (s->head - 1 + s->cap) % s->cap;
	s->data[s->head] = v;

}

int pop_stack(t_stack *s)
{
	int value;

	if (s->size == 0)
		return (0);
	value = s->data[s->head];
	s->head = (s->head + 1) % s->cap;
	s->size--;
	return (value);
}

int check_double(t_ps *ps)
{
	int i;
	int j;

	i = 0;
	while (i < ps->a.size)
	{
		j = i + 1;
		while (j < ps->a.size)
		{
			if (ps->a.data[i] == ps->a.data[j])
				return (-1);
			j++;
		}
		i++;
	}
	return (0);
}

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

// OPERATIONS ON THE STACK

void op_swaps(t_ps *ps, t_op op)
{
	if (op == OP_SA || op == OP_SS)
		swap_stack(&ps->a);
	if (op == OP_SB || op == OP_SS)
		swap_stack(&ps->b);
}

void op_pushes(t_ps *ps, int op)
{
	if (op == OP_PA)
		stack_push(pop_stack(&ps->b), &ps->a);
	if (op == OP_PB)
		stack_push(pop_stack(&ps->a), &ps->b);
}

void op_rotations(t_ps *ps, t_op op)
{
	if (op == OP_RA || op == OP_RR)
		rotate_stack(&ps->a);
	if (op == OP_RB || op == OP_RR)
		rotate_stack(&ps->b);
}

void op_rrotations(t_ps *ps, t_op op)
{
	if (op == OP_RRA || op == OP_RRR)
		r_rotate_stack(&ps->a);
	if (op == OP_RRB || op == OP_RRR)
		r_rotate_stack(&ps->b);
}

static const char *op_name(t_op op)
{
	static const char *opetations[OP_COUNT] = {"sa", "sb", "ss", "pa", "pb", "ra", "rb", "rr", "rra", "rrb", "rrr"};
	
	if (op >= OP_COUNT)
		return "";

	return opetations[op];
}

void op(t_ps *ps, t_op op)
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

// IMPLEMENTING THE SIMPLE ALGORITHM

int find_min_index(t_stack *s)
{
	int i;
	int min_index;

	i = 1;
	min_index = 0;
	while (i < s->size)
	{
		if (stack_get(s, i) < stack_get(s, min_index))
			min_index = i;
		i++;
	}
	return min_index;
}

void bring_min_to_top(t_ps *ps)
{
	int min_index;
	int i;

	min_index = find_min_index(&ps->a);
	i = 0;

	while (i < min_index)
	{
		op(ps, OP_RA);
		i++;
	}
}

int rank_stack(t_stack *s);

int sort_simple(t_ps *ps)
{
	if (rank_stack(&ps->a) < 0)
		return (-1);
	while (ps->a.size > 0)
	{
		bring_min_to_top(ps);
		op(ps, OP_PB);
	}
	while (ps->b.size > 0)
		op(ps, OP_PA);
	return (0);
}

int rank_stack(t_stack  *s)
{
	int i;
	int j;
	int rank;
	int *rank_arr;

	rank_arr = malloc(sizeof(int) * s->size);
	if (!rank_arr)
		return -1;

	i = 0;
	while (i < s->size)
	{
		rank = 0;
		j = 0;
		while (j < s->size)
		{
			if (j != i && stack_get(s, i) > stack_get(s, j))
				rank++;
			j++;
		}
		rank_arr[i] = rank;
		i++;
	}

	i = 0;
	while (i < s->size)
	{
		s->data[i] = rank_arr[i];
		i++;
	}
	free(rank_arr);
	return 0;
}

int ft_sqrt(int n)
{
	int i;

	if (n <= 0)
		return (0);
	i = 1;
	while (i * i <= n)
		i++;
	return (i - 1);
}

int get_max_index(t_stack *s, int range_size)
{
	int i;
	int max_index;

	i = 1;
	max_index = 0;

	while (i < range_size)
	{
		if (stack_get(s, i) > stack_get(s, max_index))
			max_index = i;
		i++;
	}

	return max_index;
}

void bring_max_to_top(t_ps *ps, int range_size)
{
	int i;
	int max_index;

	max_index = get_max_index(&ps->b, range_size);
	i = 0;

	while (i < max_index)
	{
		op(ps, OP_RB);
		i++;
	}
	op(ps, OP_PA);
	i = 0;
	while (i < max_index)
	{
		op(ps, OP_RRB);
		i++;
	}
}


void restore_stack_a(t_ps *ps, int range, int n)
{
	int remaining;


	remaining = n % range;
	if (remaining == 0)
		remaining = range;

	while (ps->b.size > 0)
	{
		bring_max_to_top(ps, remaining);
		remaining--;
		if (remaining == 0)
			remaining = range;
	}
}


void push_range(t_ps *ps, int start, int end)
{
	int remaining;

	int rank;

	remaining = end - start;

	while (remaining > 0)
	{
		
		rank = stack_get(&ps->a, 0);
		if (rank >= start && rank < end)
		{
			op(ps, OP_PB);
			remaining--;
		} else
			op(ps, OP_RA);
	}
}

int sort_medium(t_ps *ps)
{
	int n;
	int range;
	int end;
	int start;
	n = ps->a.size;
	range = ft_sqrt(n);

	if (rank_stack(&ps->a) < 0)
		return -1;
	start = 0;
	while (start < n)
	{
		end = start + range;
		if (end > n)
			end = n;

		push_range(ps, start, end);
		start = end;
	}

	restore_stack_a(ps, range, n);
	return 0;
}

int get_max_bit(int n)
{
	int max_bit;

	max_bit = 0;

	while (n > 0)
	{
		n /= 2;
		max_bit++;
	}

	return max_bit;
}

int sort_complex(t_ps *ps)
{
	int high_rank;
	int max_bit;
	int i;
	int j;
	int top;
	int size = ps->a.size;

	if (rank_stack(&ps->a) < 0)
		return -1;

	high_rank = ps->a.size - 1;
	max_bit = get_max_bit(high_rank);
	i = 0;

		while (i < max_bit)
		{
			j = 0;
			while (j < size)
			{
				top = stack_get(&ps->a, 0);
				if ((top >> i) & 1)
					op(ps, OP_RA);
				else
					op(ps, OP_PB);
				j++;
			}
			while (ps->b.size > 0)
			{
				op(ps, OP_PA);
			}
			i++;
		}

	
	return 0;
}

float	compute_disorder(t_stack *a)
{
	float mistakes;
	float total_pairs;
	int i;
	int j;

	mistakes = 0;
	total_pairs = 0;
	i = 0;
	while (i < a->size)
	{
		j = i+1;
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


int sort_adaptive(t_ps *ps)
{
	ps->is_adaptive = 1;
	if (ps->disorder < 0.2)
	{
		ps->mode = MODE_SIMPLE;
		if(sort_simple(ps) < 0)
			return (-1);
	}
	else if (ps->disorder < 0.5)
	{
		ps->mode = MODE_MEDIUM;
		if (sort_medium(ps) < 0)
			return (-1);
	}
	else if (ps->disorder >= 0.5)
	{
		ps->mode = MODE_COMPLEX;
		if (sort_complex(ps) < 0)
			return (-1);
	}
	return 0;
}

void ft_putnbr_fd(int n, int fd)
{
	char c;

	if (n == -2147483648)
	{
		ft_putstr_fd("-2147483648", fd);
		return;
	}

	if (n < 0)
	{
		n = -n;
		write(fd, "-", 1);
	}

	if (n >= 10)
		ft_putnbr_fd(n / 10, fd);

	c = n % 10 + '0';
	write(fd, &c, 1);
}

void print_disorder(float disorder)
{

	float	precentage;
	int 	decimal;
	int	fraction;

	precentage = disorder * 100;
	decimal = (int)precentage;
	fraction = (int)((precentage - decimal) * 100);

	ft_putstr_fd("[bench] disorder: ", 2);
	ft_putnbr_fd(decimal, 2);
	ft_putstr_fd(".", 2);
	if (fraction < 10)
		ft_putstr_fd("0", 2);
	ft_putnbr_fd(fraction, 2);
	ft_putstr_fd("%", 2);
	
}

void print_bench(t_ps *ps)
{
	int i;

	const char *strategy[4] = {"Simple", "Simple", "Medium", "Complex"};
	const char *o_notation[4] = {"O(n²)", "O(n²)", "O(n√n)", "O(n log n)"};
	const char *ops[OP_COUNT] = {"sa", "sb", "ss", "pa", "pb", "ra", "rb", "rr", "rra", "rrb", "rrr"};
	print_disorder(ps->disorder);
	ft_putstr_fd("\n", 2);
	ft_putstr_fd("[bench] strategy: ", 2);
	if (ps->is_adaptive == 1)
		ft_putstr_fd("Adaptive", 2);
	else
		ft_putstr_fd(strategy[ps->mode], 2);
	ft_putstr_fd(" ", 2);
	ft_putstr_fd(o_notation[ps->mode], 2);
	ft_putstr_fd("\n", 2);
	ft_putstr_fd("[bench] total_ops: ", 2);
	ft_putnbr_fd(ps->ops_count ,2);
	ft_putstr_fd("\n", 2);

	ft_putstr_fd("[bench] ", 2);
	i = 0;
	while(i < OP_COUNT)
	{
		ft_putstr_fd(ops[i], 2);
		ft_putstr_fd(": ", 2);
		ft_putnbr_fd(ps->op_counts[i], 2);
		ft_putstr_fd(" ", 2);
		i++;

	}
	ft_putstr_fd("\n", 2);
}

void sort_two(t_ps *ps)
{
	op(ps, OP_SA);
}
void sort_three(t_ps *ps)
{
	int first;
	int second;
	int third;

	first = ps->a.head;
	second = (ps->a.head + 1) % ps->a.cap;
	third = (ps->a.head + 2) % ps->a.cap;
	if (ps->a.data[first] < ps->a.data[second] && ps->a.data[second] > ps->a.data[third] && ps->a.data[first] < ps->a.data[third])
	{
		op(ps, OP_SA);
		op(ps, OP_RA);
	}
	else if (ps->a.data[first] > ps->a.data[second] && ps->a.data[second] < ps->a.data[third] && ps->a.data[first] < ps->a.data[third])
		op(ps, OP_SA);
	else if (ps->a.data[first] < ps->a.data[second] && ps->a.data[second] > ps->a.data[third] && ps->a.data[first] > ps->a.data[third])
		op(ps, OP_RRA);
	else if(ps->a.data[first] > ps->a.data[second] && ps->a.data[second] < ps->a.data[third] && ps->a.data[first] > ps->a.data[third])
		op(ps, OP_RA);
	else if(ps->a.data[first] > ps->a.data[second] && ps->a.data[second] > ps->a.data[third] && ps->a.data[first] > ps->a.data[third])
	{
		op(ps, OP_SA);
		op(ps, OP_RRA);
	}
}
void sort_four(t_ps *ps)
{
	bring_min_to_top(ps);
	op(ps, OP_PB);
	sort_three(ps);
	op(ps, OP_PA);
}
void sort_five(t_ps *ps)
{
	bring_min_to_top(ps);
	op(ps, OP_PB);
	bring_min_to_top(ps);
	op(ps, OP_PB);
	sort_three(ps);
	op(ps, OP_PA);
	op(ps, OP_PA);
}

void manual_ops(t_ps *ps)
{
	if (ps->a.size == 2)
        sort_two(ps);
    else if (ps->a.size == 3)
        sort_three(ps);
    else if (ps->a.size == 4)
        sort_four(ps);
    else if (ps->a.size == 5)
        sort_five(ps);
}

int sort_router(t_ps *ps)
{
	ps->disorder = compute_disorder(&ps->a);
	
	if (ps->disorder == 0)
	{
		if (ps->is_bench == 1)
			print_bench(ps);
		return (0);
	}
	if (ps->a.size <= 5)
		manual_ops(ps);
	else if (ps->is_adaptive == 1 || ps->mode == MODE_NONE)
	{
		if (sort_adaptive(ps) < 0)
			return (-1);
	}
	else if (ps->mode == MODE_SIMPLE)
	{
		if(sort_simple(ps) < 0)
			return (-1);
	}
	else if (ps->mode == MODE_MEDIUM)
	{
		if (sort_medium(ps) < 0)
			return (-1);
	}
	else if (ps->mode == MODE_COMPLEX)
	{
		if (sort_complex(ps) < 0)
			return (-1);
	}
	if (ps->is_bench == 1)
	 	print_bench(ps);
	return 0;
}

int main(int argc, char **argv)
{
	char **new_list;
	int input_count;
	int new_ac;
	t_ps *ps;

	if (argc == 1)
		return (0);
	new_list = get_inputs(argc, argv, &new_ac);
	if (!new_list)
		return (write(2, "Error\n", 6), 1);
	ps = malloc(sizeof(t_ps));
	if (!ps)
		return (free_arr(new_list, new_ac), 1);
	init_ps(ps);
	input_count = inputs_checker(new_list, ps);
	if (input_count  <= 0 || allocate_stack(ps, (size_t)input_count) < 0)
	{
		free_stack(ps);
		free_arr(new_list, new_ac);
		return (write(2, "Error\n", 6), 1);
	}
	else
	{
		if (push_number(new_list, new_ac, ps) < 0)
		{
			free_stack(ps);
			free_arr(new_list, new_ac);
			return (write(2, "Error\n", 6), 1);
		}
	}
	if (check_double(ps) < 0)
	{
		free_stack(ps);
		free_arr(new_list, new_ac);
		return (write(2, "Error\n", 6), 1);
	}
	if (sort_router(ps) < 0)
	{
		free_stack(ps);
		free_arr(new_list, new_ac);
		return (write(2, "Error\n", 6), 1);
	}
	free_arr(new_list, new_ac);
	free_stack(ps);
	
}