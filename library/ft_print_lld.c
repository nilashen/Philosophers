/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_lld.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/04 13:51:04 by nashena           #+#    #+#             */
/*   Updated: 2025/10/04 15:49:29 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libutils.h"

int	ft_print_lld(long long num)
{
	int	print_count;

	print_count = 0;
	if (num == -9223372036854775807LL - 1)
	{
		write(1, "-9223372036854775808", 20);
		return (20);
	}
	if (num < 0)
	{
		write(1, "-", 1);
		num = -1 * num;
		print_count++;
	}
	if (num >= 10)
		print_count += ft_print_lld(num / 10);
	print_count++;
	num = (num % 10) + 48;
	ft_putchar(num);
	return (print_count);
}
