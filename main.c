#include "push_swap.h"

static int	input_error(t_stack *a)
{
	free_stack(a);
	ft_putendl_fd("Error", STDERR_FILENO);
	return (1);
}

int	main(int argc, char **argv)
{
	t_strategy	strategy;
	t_stack		*a;
	t_stack		*b;
	int			bench;
	int			first_number;

	if (argc < 2)
		return (0);
	first_number = parse_options(argv, &strategy, &bench);
	argv += first_number;
	a = new_stack();
	if (!a || !*argv || parse_numbers(a, argv))
		return (input_error(a));
	b = new_stack();
	if (!b)
		return (input_error(a));
	run_strategy(a, b, strategy, bench);
	free_stack(a);
	free_stack(b);
	return (0);
}
