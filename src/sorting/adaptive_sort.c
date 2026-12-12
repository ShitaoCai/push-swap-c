#include "push_swap.h"

t_strategy	adaptive_sort(t_stack *a, t_stack *b, double disorder)
{
	if (disorder == 0.0)
		return (STRATEGY_NONE);
	if (disorder < 0.2)
	{
		simple_sort(a, b);
		return (STRATEGY_SIMPLE);
	}
	if (disorder < 0.5)
	{
		medium_sort(a, b);
		return (STRATEGY_MEDIUM);
	}
	complex_sort(a, b);
	return (STRATEGY_COMPLEX);
}
