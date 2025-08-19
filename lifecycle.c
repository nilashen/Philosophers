/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lifecycle.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 13:23:12 by nashena           #+#    #+#             */
/*   Updated: 2025/08/19 16:54:32 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
void	*philo_lifecycle(void *philosopher)
{
	t_philo	*philo;

	philo = (t_philo *)philosopher;
	if (philo->data->count_philo == 1)
	{
		print_message("has taken a fork", philo, philo->id);
		ft_usleep(philo->data->time_to_die);
		print_message("died", philo, philo->id);
		return (NULL);
	}
	return (NULL);
}
