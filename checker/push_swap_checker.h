#ifndef PUSH_SWAP
# define PUSH_SWAP
# include <stdlib.h>
# include <unistd.h>
#include <limits.h>

typedef struct s_stack{
	int *data;
	int head;
	int size;
	int cap;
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
} t_op;

// typedef enum e_mode
// {
// 	MODE_NONE,
// 	MODE_SIMPLE,
// 	MODE_MEDIUM,
// 	MODE_COMPLEX
// } t_mode;

typedef struct s_ps {
	t_stack a;
	t_stack b;
	// int	mode;
	// int is_adaptive;
	// int		is_bench;
	// int ops_count;
	// int op_counts[OP_COUNT];
	float disorder;
} t_ps;

#endif