#ifndef PUSH_SWAP
# define PUSH_SWAP
# include <stdlib.h>
# include <unistd.h>


typedef struct s_stack{

	int *data;
	int head;
	size_t size;
	size_t cap;
}	t_stack;


typedef struct s_ps {
	t_stack a;
	t_stack b;
} t_ps;

#endif