#include "libft.h"

char	*ft_strdup(const char *s)
{
	char	*ptr;
	size_t	n;

	n = ft_strlen(s) + 1;
	ptr = malloc(n);
	if (!ptr)
		return (NULL);
	ft_memcpy(ptr, s, n);
	return (ptr);
}
