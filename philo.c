/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 19:56:55 by nashena           #+#    #+#             */
/*   Updated: 2025/08/20 11:10:16 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int argc, char **argv)
{
	t_data			data;
	t_philo			*philos;
	pthread_mutex_t	*forks;
	pthread_t		monitor_thread;
	int				i;
	
	if (check_args(argc, argv) == 1)
		return (1);
	init_data(&data, argv);
	philos = malloc(sizeof(t_philo) * data.count_philo);
	forks = malloc(sizeof(pthread_mutex_t) * data.count_philo);
	if (!philos || !forks)
		return (1);
	init_forks(forks, data.count_philo);
	init_philos(philos, &data, forks, argv);
	if (pthread_create(&monitor_thread, NULL, &monitor, philos) != 0)
		return (1);
	i = -1;
		while (++i < data.count_philo)
		{
			if (pthread_create(&philos[i].thread, NULL, &philo_lifecycle, &philos[i]) != 0)
				return (1);
		}
	pthread_join(monitor_thread, NULL);
	i = -1;
	while (++i < data.count_philo)
		pthread_join(philos[i].thread, NULL);
	return (0);
}