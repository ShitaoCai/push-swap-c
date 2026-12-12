#include "push_swap.h"

static void	push_stack(t_stack *dst, t_stack *src)
{
	t_node	*temp;

	temp = src->top;
	src->top = src->top->next;
	if (src->top)
		src->top->prev = NULL;
	src->size--;
	if (src->size == 0)
		src->bottom = NULL;
	temp->prev = NULL;
	temp->next = dst->top;
	if (dst->top)
		dst->top->prev = temp;
	dst->top = temp;
	dst->size++;
	if (dst->size == 1)
		dst->bottom = dst->top;
}

void	pa(t_stack *a, t_stack *b)
{
	if (!a || !b || !b->top)
		return ;
	push_stack(a, b);
	emit_move(a, MOVE_PA);
}

void	pb(t_stack *a, t_stack *b)
{
	if (!a || !b || !a->top)
		return ;
	push_stack(b, a);
	emit_move(b, MOVE_PB);
}
