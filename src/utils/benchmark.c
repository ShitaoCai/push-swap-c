#include "push_swap.h"

static void	put_move_count(unsigned long long count)
{
	if (count >= 10)
		put_move_count(count / 10);
	ft_putchar_fd('0' + (char)(count % 10), STDERR_FILENO);
}

static void	print_disorder(double disorder)
{
	int	percent;
	int	decimals;

	percent = (int)(disorder * 10000.0 + 0.5);
	decimals = percent % 100;
	ft_putstr_fd("[bench] Disorder: ", STDERR_FILENO);
	ft_putnbr_fd(percent / 100, STDERR_FILENO);
	ft_putchar_fd('.', STDERR_FILENO);
	if (decimals < 10)
		ft_putchar_fd('0', STDERR_FILENO);
	ft_putnbr_fd(decimals, STDERR_FILENO);
	ft_putendl_fd("%", STDERR_FILENO);
}

static void	print_strategy(t_strategy strategy, t_strategy method)
{
	const char	*description;

	description = "Already sorted / O(1)";
	if (method == STRATEGY_SIMPLE)
		description = "Simple / O(n^2)";
	else if (method == STRATEGY_MEDIUM)
		description = "Medium / O(n √n)";
	else if (method == STRATEGY_COMPLEX)
		description = "Complex / O(n log n)";
	ft_putstr_fd("[bench] Strategy: ", STDERR_FILENO);
	if (strategy == STRATEGY_ADAPTIVE)
		ft_putstr_fd("Adaptive -> ", STDERR_FILENO);
	ft_putendl_fd((char *)description, STDERR_FILENO);
}

static void	print_move_counts(const unsigned long long *counts)
{
	int			move;
	const char	*name;

	move = 0;
	while (move < MOVE_COUNT)
	{
		name = move_name((t_move)move);
		ft_putstr_fd("[bench] ", STDERR_FILENO);
		write(STDERR_FILENO, name, ft_strlen(name) - 1);
		ft_putstr_fd(": ", STDERR_FILENO);
		put_move_count(counts[move]);
		ft_putchar_fd('\n', STDERR_FILENO);
		move++;
	}
}

void	print_benchmark(const unsigned long long *counts, double disorder,
		t_strategy strategy, t_strategy method)
{
	unsigned long long	total;
	int					move;

	total = 0;
	move = 0;
	while (move < MOVE_COUNT)
	{
		total += counts[move];
		move++;
	}
	print_disorder(disorder);
	print_strategy(strategy, method);
	ft_putstr_fd("[bench] Total operations: ", STDERR_FILENO);
	put_move_count(total);
	ft_putchar_fd('\n', STDERR_FILENO);
	print_move_counts(counts);
}
