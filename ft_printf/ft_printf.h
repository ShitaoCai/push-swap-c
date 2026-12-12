#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include "../libft/libft.h"
# include <stdarg.h>

int	ft_printf(const char *format, ...);
int	ft_printf_utils(const char c, va_list args);
int	print_char(va_list args);
int	print_string(va_list args);
int	print_number(va_list args);
int	print_unsigned(va_list args);
int	print_hex(va_list args, char c);
int	print_address(va_list args);
int	print_percent(void);
#endif
