#include "push_swap.h"

static long long	argument_checker(const char *nptr)
{
	long long	conv;
	long long	minus;

	conv = 0;
	minus = 1;
	if (*nptr == '-')
		minus = -1;
	if (*nptr == '+' || *nptr == '-')
		nptr++;
	if (!(*nptr))
		return (LLONG_MIN);
	while ('0' <= *nptr && *nptr <= '9')
	{
		conv = conv * 10 + (*nptr - '0');
		if ((conv * minus) < INT_MIN || INT_MAX < (conv * minus))
			return (LLONG_MIN);
		nptr++;
	}
	if (*nptr)
		return (LLONG_MIN);
	return (conv * minus);
}

static int	is_dupe(t_stack *a, int arg)
{
	t_node	*check;

	check = a->top;
	while (check)
	{
		if (check->value == arg)
			return (1);
		check = check->next;
	}
	return (0);
}

int	parse_numbers(t_stack *a, char **args)
{
	long long	number;

	while (*args)
	{
		number = argument_checker(*args);
		if (number == LLONG_MIN)
			return (1);
		if (is_dupe(a, (int)number))
			return (1);
		if (add_to_stack_bottom(a, (int)number))
			return (1);
		args++;
	}
	return (0);
}
