#include "push_swap.h"

const char	*move_name(t_move move)
{
	static const char *const	names[MOVE_COUNT] = {
		"sa\n", "sb\n", "ss\n", "pa\n", "pb\n", "ra\n",
		"rb\n", "rr\n", "rra\n", "rrb\n", "rrr\n"
	};

	return (names[move]);
}

static void	print_move(t_move move)
{
	const char	*name;

	name = move_name(move);
	write(STDOUT_FILENO, name, ft_strlen(name));
}

void	emit_move(t_stack *stack, t_move move)
{
	if (stack->move_counts)
		stack->move_counts[move]++;
	print_move(move);
}
