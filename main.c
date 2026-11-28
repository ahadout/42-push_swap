#include "header/push_swap.h"
#include <stdio.h>
#include <limits.h>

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
				if (!inputs_list)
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
	while (str[i] && ft_isdigit(str[i]))
		i++;

	if (str[i] != '\0')
		return -1;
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

int validate_flag(char *str)
{
	if (ft_strcmp(str, "--simple") == 0)
		return 0;
	else if (ft_strcmp(str, "--medium") == 0)
		return 0;
	else if (ft_strcmp(str, "--complex") == 0)
		return 0;
	else if (ft_strcmp(str, "--adaptive") == 0)
		return 0;
	else if (ft_strcmp(str, "--bench") == 0)
		return 0;
	return -1;
}

int inputs_checker(char **inputs_list)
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
				return -1;
			else
				count++;
		} else if (validate_flag(inputs_list[i]) < 0) {
			return -1;
		}
		i++;
	}
	return count;
}


int  overflow(long result)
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
	if (str[i] == '\0')
	{
		printf("Error\n");
		exit(1);
	}
	while (str[i] && ft_isdigit(str[i]))
	{
		result = result * 10 + (str[i] - '0');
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

void push_number(char **new_list, int new_ac, t_ps *ps)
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
			if (overflow(result) < 0)
			{
					free_stack(ps);
					printf("Error\n");
					exit(1);
			}
			stack_push((int)result, &ps->a);
		}
		i--;
	}
}


int init_stack(t_ps *ps, size_t input_count)
{
	ps->a.data = malloc(input_count);
	if (!(ps->a.data))
		return -1;
	
	ps->b.data = malloc(input_count);
	if (!(ps->b.data))
		return -1;
	ps->a.cap = input_count;
	ps->b.cap = input_count;
	ps->a.size = 0;
	ps->b.size = 0;
	ps->a.head = 0;
	ps->b.head = 0;
	return 0;
}

int main(int argc, char **argv)
{
	char **new_list;
	int input_count;
	int new_ac;
	t_ps *ps;
	int i;

	new_list = get_inputs(argc, argv, &new_ac);
	ps = malloc(sizeof(t_ps));
	// ps->a.data = NULL;
	// ps->b.data = NULL;
	if (argc == 0)
		return (0);

	input_count  = inputs_checker(new_list);
	if (input_count  < 0)
		printf("Error\n");
	else if (init_stack(ps, (size_t)input_count) < 0)
		printf("Error\n");
	else
		push_number(new_list, new_ac, ps);

	i = 0;

	while (i < ps->a.size)
	{
		printf("%d\n", stack_get(&ps->a, i));
		i++;
	}
	
	printf("list : %d\n", input_count);
}

// last thing we did today is the push function!
// OP:
// SWAP STACK
// ROTATE STACK
// REVERSE ROTATE STACK
// POP FROM STACK