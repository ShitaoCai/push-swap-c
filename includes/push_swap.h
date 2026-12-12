#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <limits.h>
# include "libft.h"
# include "ft_printf.h"

typedef struct s_node
{
	int				value;
	unsigned int	rank;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

typedef struct s_stack
{
	t_node				*top;
	t_node				*bottom;
	unsigned int		size;
	unsigned long long	*move_counts;
}	t_stack;

typedef enum e_move
{
	MOVE_SA,
	MOVE_SB,
	MOVE_SS,
	MOVE_PA,
	MOVE_PB,
	MOVE_RA,
	MOVE_RB,
	MOVE_RR,
	MOVE_RRA,
	MOVE_RRB,
	MOVE_RRR,
	MOVE_COUNT
}	t_move;

typedef enum e_strategy
{
	STRATEGY_NONE,
	STRATEGY_SIMPLE,
	STRATEGY_MEDIUM,
	STRATEGY_COMPLEX,
	STRATEGY_ADAPTIVE
}	t_strategy;

const char	*move_name(t_move move);
void		emit_move(t_stack *stack, t_move move);
void		print_benchmark(const unsigned long long *counts, double disorder,
				t_strategy strategy, t_strategy method);

/* Swap operations */
void		sa(t_stack *a);
void		sb(t_stack *b);
void		ss(t_stack *a, t_stack *b);

/* Push operations */
void		pa(t_stack *a, t_stack *b);
void		pb(t_stack *a, t_stack *b);

/* Rotate operations */
void		ra(t_stack *a);
void		rb(t_stack *b);
void		rr(t_stack *a, t_stack *b);

/* Reverse rotate operations */
void		rra(t_stack *a);
void		rrb(t_stack *b);
void		rrr(t_stack *a, t_stack *b);

/* Parsing */
t_stack		*new_stack(void);
int			add_to_stack_bottom(t_stack *a, int number);
void		free_stack(t_stack *stack);
t_node		*new_node(int number);
int			parse_numbers(t_stack *a, char **args);

/* Disorder metric */
double		disorder_ratio(t_stack *a);

/* Strategy selection */
int			parse_options(char **args, t_strategy *strategy, int *bench);
void		run_strategy(t_stack *a, t_stack *b, t_strategy strategy,
				int bench);

/* Sorting */
void		simple_sort(t_stack *a, t_stack *b);
int			assign_ranks(t_stack *a);
void		medium_sort(t_stack *a, t_stack *b);
void		complex_sort(t_stack *a, t_stack *b);
t_strategy	adaptive_sort(t_stack *a, t_stack *b, double disorder);

#endif
