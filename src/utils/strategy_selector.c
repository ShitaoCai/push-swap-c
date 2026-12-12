#include "push_swap.h"

static t_strategy	strategy_selector(const char *arg)
{
	if (ft_strncmp(arg, "--simple", sizeof("--simple")) == 0)
		return (STRATEGY_SIMPLE);
	if (ft_strncmp(arg, "--medium", sizeof("--medium")) == 0)
		return (STRATEGY_MEDIUM);
	if (ft_strncmp(arg, "--complex", sizeof("--complex")) == 0)
		return (STRATEGY_COMPLEX);
	if (ft_strncmp(arg, "--adaptive", sizeof("--adaptive")) == 0)
		return (STRATEGY_ADAPTIVE);
	return (STRATEGY_NONE);
}

int	parse_options(char **args, t_strategy *strategy, int *bench)
{
	int	i;

	*strategy = STRATEGY_NONE;
	*bench = 0;
	i = 1;
	while (args[i])
	{
		if (!*bench && ft_strncmp(args[i], "--bench", sizeof("--bench")) == 0)
			*bench = 1;
		else
		{
			if (*strategy != STRATEGY_NONE)
				break ;
			*strategy = strategy_selector(args[i]);
			if (*strategy == STRATEGY_NONE)
				break ;
		}
		i++;
	}
	if (*strategy == STRATEGY_NONE)
		*strategy = STRATEGY_ADAPTIVE;
	return (i);
}

static t_strategy	sort_stacks(t_stack *a, t_stack *b, t_strategy strategy,
		double disorder)
{
	if (strategy == STRATEGY_SIMPLE)
		simple_sort(a, b);
	else if (strategy == STRATEGY_MEDIUM)
		medium_sort(a, b);
	else if (strategy == STRATEGY_COMPLEX)
		complex_sort(a, b);
	else
		return (adaptive_sort(a, b, disorder));
	return (strategy);
}

void	run_strategy(t_stack *a, t_stack *b, t_strategy strategy, int bench)
{
	unsigned long long	counts[MOVE_COUNT];
	double				disorder;
	t_strategy			method;

	disorder = 0.0;
	if (bench || strategy == STRATEGY_ADAPTIVE)
		disorder = disorder_ratio(a);
	if (bench)
	{
		ft_bzero(counts, sizeof(counts));
		a->move_counts = counts;
		b->move_counts = counts;
	}
	method = sort_stacks(a, b, strategy, disorder);
	if (bench)
	{
		a->move_counts = NULL;
		b->move_counts = NULL;
		print_benchmark(counts, disorder, strategy, method);
	}
}
