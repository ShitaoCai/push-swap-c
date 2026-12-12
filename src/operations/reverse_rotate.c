#include "push_swap.h"

static void	reverse_rotate_stack(t_stack *stack)
{
	t_node	*node;

	if (!stack || stack->size < 2)
		return ;
	node = stack->bottom;
	stack->bottom = node->prev;
	stack->bottom->next = NULL;
	node->prev = NULL;
	node->next = stack->top;
	stack->top->prev = node;
	stack->top = node;
}

void	rra(t_stack *a)
{
	if (!a || a->size < 2)
		return ;
	reverse_rotate_stack(a);
	emit_move(a, MOVE_RRA);
}

void	rrb(t_stack *b)
{
	if (!b || b->size < 2)
		return ;
	reverse_rotate_stack(b);
	emit_move(b, MOVE_RRB);
}

void	rrr(t_stack *a, t_stack *b)
{
	int	changed;

	changed = 0;
	if (a && a->size >= 2)
	{
		reverse_rotate_stack(a);
		changed = 1;
	}
	if (b && b->size >= 2)
	{
		reverse_rotate_stack(b);
		changed = 1;
	}
	if (!a)
		a = b;
	if (changed)
		emit_move(a, MOVE_RRR);
}
