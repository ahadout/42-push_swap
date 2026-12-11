#include "push_swap_checker.h"
#include "get_next_line.h"

int	ft_isspace(char str)
{
	return(str == ' ' || (str >= 9 && str <= 13));
}

int word_count(char *str)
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

int inputs_checker(char **inputs_list)
{
	int i;
	int  count;

	i = 0;
	count = 0;
	while(inputs_list[i])
	{
			if (validate_num(inputs_list[i]) < 0)
				return (-1);
			else
				count++;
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
			result = ft_atoi(new_list[i]);
			if (check_overflow(result) < 0)
				return (-1);
			stack_push((int)result, &ps->a);
		i--;
	}
	return (0);
}


void init_ps(t_ps *ps)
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
	int tmp;
	
	if (s->size < 2)
		return ;
	tmp = s->data[s->head];
	s->data[s->head] = s->data[(s->head + 1) % s->cap];
	s->data[(s->head + 1) % s->cap] = tmp;
}

void rotate_stack(t_stack *s)
{
	int v;

	if (s->size < 2)
		return ;
	v = stack_get(s, 0);
	s->head = (s->head + 1) % s->cap;
	s->data[(s->head + s->size - 1) % s->cap] = v;
}

void r_rotate_stack(t_stack *s)
{
	int v;

	if (s->size < 2)
		return ;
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

void op_swaps(t_ps *ps, t_op op)
{
	if (op == OP_SA || op == OP_SS)
		swap_stack(&ps->a);
	if (op == OP_SB || op == OP_SS)
		swap_stack(&ps->b);
}

void op_pushes(t_ps *ps, int op)
{
	if (op == OP_PA && ps->b.size > 0)
		stack_push(pop_stack(&ps->b), &ps->a);
	if (op == OP_PB && ps->a.size > 0)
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

void op(t_ps *ps, t_op op)
{
	op_pushes(ps, op);
	op_swaps(ps, op);
	op_rotations(ps, op);
	op_rrotations(ps, op);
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

int get_op_from_move(t_ps *ps, char *move)
{
	if(ft_strcmp(move, "sa\n") == 0)
		return (op(ps, OP_SA), 0);
	else if(ft_strcmp(move, "sb\n") == 0)
		return (op(ps, OP_SB), 0);
	else if(ft_strcmp(move, "ss\n") == 0)
		return (op(ps, OP_SS), 0);
	else if(ft_strcmp(move, "pa\n") == 0)
		return (op(ps, OP_PA), 0);
	else if(ft_strcmp(move, "pb\n") == 0)
		return ((op(ps, OP_PB), 0));
	else if(ft_strcmp(move, "ra\n") == 0)
		return (op(ps, OP_RA), 0);
	else if(ft_strcmp(move, "rb\n") == 0)
		return (op(ps, OP_RB), 0);
	else if(ft_strcmp(move, "rr\n") == 0)
		return (op(ps, OP_RR), 0);
	else if (ft_strcmp(move, "rra\n") == 0)
		return (op(ps, OP_RRA), 0);
	else if (ft_strcmp(move, "rrb\n") == 0)
		return (op(ps, OP_RRB), 0);
	else if(ft_strcmp(move, "rrr\n") == 0)
		return (op(ps, OP_RRR), 0);
	else
		return (-1);
}

int check_moves(t_ps *ps)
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
	return (compute_disorder(&ps->a) == 0 ? 0 : -1);
}

int main(int argc, char **argv)
{
	char **new_list;
	int input_count;
	int new_ac;
	int	check_result;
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
	input_count = inputs_checker(new_list);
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
	check_result = check_moves(ps);
	if (check_result == -2)
		write(2, "Error\n", 6);
	else if (check_result == -1)
		write(1, "KO\n", 3);
	else
		write(1, "OK\n", 3);
	free_arr(new_list, new_ac);
	free_stack(ps);
}