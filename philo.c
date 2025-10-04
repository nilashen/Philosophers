/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 19:56:55 by nashena           #+#    #+#             */
/*   Updated: 2025/10/04 16:47:07 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	create_philosophers(t_data *data, t_philo *philos)
{
	int	i;

	i = 0;
	data->start_time = get_current_time();
	while (i < data->count_philo)
	{
		philos[i].last_meal = get_current_time();
		if (pthread_create(&philos[i].thread, NULL, philo_lifecycle,
				&philos[i]))
		{
			destroy_all(philos, data);
			return (1);
		}
		i++;
	}
	return (0);
}

int	start_monitoring(t_data *data, t_philo *philos)
{
	pthread_t	monitor_thread;
	int			i;

	if (pthread_create(&monitor_thread, NULL, monitor, philos))
	{
		destroy_all(philos, data);
		return (1);
	}
	pthread_join(monitor_thread, NULL);
	i = -1;
	while (++i < data->count_philo)
		pthread_join(philos[i].thread, NULL);
	return (0);
}

int	main(int argc, char **argv)
{
	t_data		data;
	t_philo		*philos;

	if (check_args(argc, argv))
		return (1);
	if (init_data(&data, argc, argv))
		return (1);
	if (init_philos(&philos, &data))
		return (destroy_all(NULL, &data), 1);
	if (create_philosophers(&data, philos))
		return (1);
	if (start_monitoring(&data, philos))
		return (1);
	destroy_all(philos, &data);
	return (0);
}
