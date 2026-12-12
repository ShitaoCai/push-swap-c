#include "push_swap.h"

static long long	count_mistakes(t_node *first)
{
	long long	mistakes;
	t_node		*after;

	mistakes = 0;
	while (first)
	{
		after = first->next;
		while (after)
		{
			if (first->value > after->value)
				mistakes += 1;
			after = after->next;
		}
		first = first->next;
	}
	return (mistakes);
}

double	disorder_ratio(t_stack *a)
{
	long long	size_a;
	long long	mistakes;
	long long	pairs;

	size_a = a->size;
	if (size_a < 2)
		return (0);
	pairs = (size_a * (size_a - 1)) / 2;
	mistakes = count_mistakes(a->top);
	return ((double)mistakes / (double)pairs);
}
