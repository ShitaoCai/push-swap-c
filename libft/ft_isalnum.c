#include "libft.h"

int	ft_isalnum(int c)
{
	if ((c >= '0' && c <= '9')
		|| (c >= 'A' && c <= 'Z')
		|| (c >= 'a' && c <= 'z'))
		return (1);
	return (0);
}

/* #include <stdio.h>
int	main()
{
	int i;
	i = ft_isalnum('c');
	printf("%d", i);
}
 */