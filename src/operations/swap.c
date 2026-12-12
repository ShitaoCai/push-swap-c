#include "push_swap.h"

static void	swap_stack(t_stack *stack)
{
	int	temp;

	if (!stack || stack->size < 2)
		return ;
	temp = stack->top->value;
	stack->top->value = stack->top->next->value;
	stack->top->next->value = temp;
}

void	sa(t_stack *a)
{
	if (!a || a->size < 2)
		return ;
	swap_stack(a);
	emit_move(a, MOVE_SA);
}

void	sb(t_stack *b)
{
	if (!b || b->size < 2)
		return ;
	swap_stack(b);
	emit_move(b, MOVE_SB);
}

void	ss(t_stack *a, t_stack *b)
{
	int	changed;

	changed = 0;
	if (a && a->size >= 2)
	{
		swap_stack(a);
		changed = 1;
	}
	if (b && b->size >= 2)
	{
		swap_stack(b);
		changed = 1;
	}
	if (!a)
		a = b;
	if (changed)
		emit_move(a, MOVE_SS);
}
