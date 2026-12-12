int	ft_tolower(int c)
{
	if (c >= 'A' && c <= 'Z')
		c = c + ('a' - 'A');
	return (c);
}

/* #include <stdio.h>

int	main(void)
{
	printf("%i", ft_tolower('B'));
	return (0);
} */
