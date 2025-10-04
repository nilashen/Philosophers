/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_us.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 14:10:48 by nashena           #+#    #+#             */
/*   Updated: 2025/10/04 14:10:26 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libutils.h"

int	ft_putunsign(unsigned int num)
{
	int				print_count;
	unsigned int	n;

	print_count = 0;
	if (num >= 10)
		print_count += ft_putunsign(num / 10);
	n = (num % 10) + '0';
	print_count += ft_putchar((char)n);
	return (print_count);
}
