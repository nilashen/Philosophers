/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 14:10:51 by nashena           #+#    #+#             */
/*   Updated: 2025/10/04 15:48:53 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libutils.h"

static int	ft_parsetype_long(const char *str, va_list amount, int *skip)
{
	*skip = 0;
	if (str[0] == 'l' && str[1] == 'l' && str[2] == 'd')
	{
		*skip = 2;
		return (ft_print_lld(va_arg(amount, long long)));
	}
	if (str[0] == 'l' && str[1] == 'd')
	{
		*skip = 1;
		return (ft_print_lld(va_arg(amount, long)));
	}
	return (0);
}

int	ft_parsetype(const char *str, va_list amount, int *skip)
{
	unsigned int	print_count;

	*skip = 0;
	print_count = 0;
	if (*str == 'l')
		return (ft_parsetype_long(str, amount, skip));
	if (*str == 'c')
		print_count += ft_putchar(va_arg(amount, int));
	else if (*str == 's')
		print_count += ft_putstr(va_arg(amount, char *));
	else if (*str == 'd' || *str == 'i')
		print_count += ft_print_id(va_arg(amount, int));
	else if (*str == 'u')
		print_count += ft_putunsign(va_arg(amount, unsigned int));
	else if (*str == 'p')
		print_count += ft_putptr(va_arg(amount, void *));
	else if (*str == 'x' || *str == 'X')
		print_count += ft_puthex(va_arg(amount, unsigned int), str);
	else if (*str == '%')
		print_count += ft_putchar('%');
	return (print_count);
}

int	ft_printf(const char *str, ...)
{
	int		print_count;
	int		i;
	int		skip;
	va_list	arglist;

	print_count = 0;
	i = 0;
	va_start(arglist, str);
	while (str[i])
	{
		if (str[i] != '%')
			print_count += ft_putchar(str[i]);
		else
		{
			i++;
			print_count += ft_parsetype(&str[i], arglist, &skip);
			i += skip;
		}
		i++;
	}
	va_end(arglist);
	if (print_count < 0)
		return (-1);
	return (print_count);
}
