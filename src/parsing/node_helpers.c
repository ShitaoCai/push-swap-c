#include "push_swap.h"

t_node	*new_node(int number)
{
	t_node	*node;

	node = malloc(sizeof(t_node));
	if (!node)
		return (NULL);
	node -> value = number;
	node -> rank = 0;
	node -> next = NULL;
	node -> prev = NULL;
	return (node);
}
